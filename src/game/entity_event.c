// SPDX-License-Identifier: AGPL-3.0-or-later
// The entity_event module (EntityFireEvent to EntityListFindClass): see
// entity_event.h.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "solid.h"
#include "rng.h"
#include "actor.h"
#include "entity_event.h"
#include "script.h"

// The x-z searches skip the entities more than this far above or below `ent`
// (20.12).
#define SEARCH_HEIGHT (4000 << 12)

// The enemy lists, terminated by -1 (Wild 9 Recomp: LIST_ENEMY 2,
// LIST_SPAWNER 3).
static s32 s_EnemyLists[] = {2, 3, -1};

// Runs the script the entity's VCIB record gives for `event`: a BOX_* type
// from the collision pass, ENTITY_EVENT_DEATH or ENTITY_EVENT_REMOVE (an
// offset of 0 is no script). It runs on a thread on the stack that shares the
// main thread's registers, until it yields: it is never resumed.
void EntityFireEvent(EntityData* data, s32 event) {
    ScriptCtx ctx;
    s32 offset;
    s32 i;
    s32* src;
    s32* dst;

    if (data->mainThread.record == NULL) {
        return;
    }
    // Each case reloads the record (`lw 0x14C($s0)`), as the ROM does: a local
    // for it is loaded once.
    switch (event) {
    case BOX_ATTACK:
        offset = data->mainThread.record->attackScript;
        break;
    case BOX_TOUCH:
        offset = data->mainThread.record->touchScript;
        break;
    case BOX_HURT:
        offset = data->mainThread.record->hurtScript;
        break;
    // Nothing fires event 4: the collision pass tests no type 4 box.
    case 4:
        offset = data->mainThread.record->event4Script;
        break;
    case BOX_BODY:
        offset = data->mainThread.record->bodyScript;
        break;
    case ENTITY_EVENT_DEATH:
        offset = 0;
        if (!(data->flags.half[0] & ENTITY_DEATH_FIRED)) {
            data->flags.half[0] |= ENTITY_DEATH_FIRED;
            offset = data->mainThread.record->deathScript;
        }
        break;
    case ENTITY_EVENT_REMOVE:
        offset = data->mainThread.record->removeScript;
        break;
    default:
        g_ErrorCount++;
        offset = 0;
        break;
    }
    if (offset != 0) {
        // 16 words: the 15 registers of `regs` and `entity`, right after
        // them. They are copied back below.
        src = data->mainThread.regs;
        dst = ctx.regs;
        for (i = 0; i < 16; i++) {
            *dst++ = *src++;
        }
        ctx.base = data->mainThread.base;
        ctx.unk50 = data->mainThread.unk50;
        ctx.record = data->mainThread.record;
        ctx.pc = data->mainThread.base + offset;
        ctx.waitFrames = 1;
        ctx.loopStart = NULL;
        ctx.returnPc = NULL;
        ScriptThreadRun(&ctx);
        src = ctx.regs;
        dst = data->mainThread.regs;
        for (i = 0; i < 16; i++) {
            *dst++ = *src++;
        }
    }
}

// Adds `amount` to the hit points; damage is negative, and Wex takes half of
// it on easy. Returns -1, changing nothing, if the entity is invulnerable, 1
// if hit points remain, else 0, with ENTITY_DEAD set on any entity but Wex.
s32 EntityApplyDamage(EntityData* data, s32 amount) {
    if ((data->classId == ACTOR_CLASS_WEX) && (amount < 0) &&
        (g_ScriptGlobals.vars.difficulty == DIFFICULTY_EASY)) {
        amount >>= 1;
    }
    if (!(data->props.flags & PROPS_INVULNERABLE)) {
        data->props.hitPoints += amount;
        if (data->props.hitPoints <= 0) {
            data->props.hitPoints = 0;
            if (data->classId != ACTOR_CLASS_WEX) {
                data->flags.half[0] |= ENTITY_DEAD;
            }
            return 0;
        }
        return 1;
    }
    return -1;
}

// Script op 0x00: the entity of class `classId` in `list` nearest to `ent` in
// x and z. A negative `list` searches every list; a negative `classId` takes
// any class but ent's ignoreClass and ignores `variant`. With both negative
// nothing matches: EntityFindNearestOfClass compares the u16 class with the
// negative value.
Entity* EntityFindNearest(Entity* ent, s32 list, s32 classId, s32 variant) {
    Entity* found;

    if (list < 0) {
        found = EntityFindNearestOfClass(ent, classId, variant);
    } else if (classId >= 0) {
        found = EntityFindNearestInListOfClass(ent, list, classId, variant);
    } else {
        found = EntityFindNearestInList(ent, list);
    }
    return found;
}

// EntityFindNearestInListOfClass over every list.
Entity* EntityFindNearestOfClass(Entity* ent, s32 classId, s32 variant) {
    s32 best = 0x7FFFFFFF;
    Entity* found = NULL;
    Entity* other;
    // A VECTOR, not two locals, here and in the other x-z searches: the ROM
    // stores vx and vz in the frame (`sw` at 0x10 and 0x18 of $sp).
    VECTOR delta;
    s32 dist;
    s32 i;

    for (i = 0; i < ENTITY_LIST_COUNT; i++) {
        for (other = g_EntityLists[i]; other != NULL; other = other->next) {
            EntityData* data;
            s32 dy;

            if (ent == other) {
                continue;
            }
            dy = ent->matrix.t[1] - other->matrix.t[1];
            if (ABS(dy) > SEARCH_HEIGHT) {
                continue;
            }
            data = other->data;
            if ((data->flags.half[0] & (ENTITY_DEAD | ENTITY_REMOVE)) ||
                (data->classId != classId)) {
                continue;
            }
            if ((variant >= 0) && (variant != data->variant)) {
                continue;
            }
            delta.vx = other->matrix.t[0] - ent->matrix.t[0];
            delta.vz = other->matrix.t[2] - ent->matrix.t[2];
            dist = ApproxDist2d(delta.vx, delta.vz);
            if (dist < best) {
                best = dist;
                found = other;
            }
        }
    }
    return found;
}

// The entity of `list` nearest to `ent` in x and z, other than `ent`, the dead
// or removed ones, those more than SEARCH_HEIGHT above or below and those of
// ent's ignoreClass.
Entity* EntityFindNearestInList(Entity* ent, s32 list) {
    Entity* other = g_EntityLists[list];
    s32 best = 0x7FFFFFFF;
    Entity* found = NULL;
    EntityData* data = ent->data;
    u16 ignoreClass = data->ignoreClass;
    VECTOR delta;
    s32 dist;

    for (; other != NULL; other = other->next) {
        EntityData* otherData;
        s32 dy;

        if (ent == other) {
            continue;
        }
        dy = ent->matrix.t[1] - other->matrix.t[1];
        if (ABS(dy) > SEARCH_HEIGHT) {
            continue;
        }
        otherData = other->data;
        if (otherData->flags.half[0] & (ENTITY_DEAD | ENTITY_REMOVE)) {
            continue;
        }
        if (otherData->classId == ignoreClass) {
            continue;
        }
        delta.vx = other->matrix.t[0] - ent->matrix.t[0];
        delta.vz = other->matrix.t[2] - ent->matrix.t[2];
        dist = ApproxDist2d(delta.vx, delta.vz);
        if (dist < best) {
            best = dist;
            found = other;
        }
    }
    return found;
}

// The collidable entity of the enemy lists nearest to `ent` in x and z
// (script op 0xA4). It skips what EntityFindNearestInList skips, except
// ignoreClass, and also class LGM.
Entity* EntityFindNearestEnemy(Entity* ent) {
    s32 best = 0x7FFFFFFF;
    Entity* found = NULL;
    Entity* other;
    VECTOR delta;
    s32 dist;
    s32 i;

    for (i = 0; s_EnemyLists[i] != -1; i++) {
        for (other = g_EntityLists[s_EnemyLists[i]]; other != NULL;
             other = other->next) {
            EntityData* data;
            s32 dy;

            if (ent == other) {
                continue;
            }
            dy = ent->matrix.t[1] - other->matrix.t[1];
            if (ABS(dy) > SEARCH_HEIGHT) {
                continue;
            }
            data = other->data;
            if ((data->flags.half[0] & (ENTITY_DEAD | ENTITY_REMOVE)) ||
                (data->classId == ACTOR_CLASS_LGM)) {
                continue;
            }
            // Negative: PROPS_PLAYER_ON_TOP.
            if (!(data->props.flags & PROPS_COLLIDABLE) ||
                (data->props.flags < 0)) {
                continue;
            }
            if (data->pathState.flags.half[0] & PATH_STATE_NOT_TARGETED) {
                continue;
            }
            delta.vx = other->matrix.t[0] - ent->matrix.t[0];
            delta.vz = other->matrix.t[2] - ent->matrix.t[2];
            dist = ApproxDist2d(delta.vx, delta.vz);
            if (dist < best) {
                best = dist;
                found = other;
            }
        }
    }
    return found;
}

// The entity of `list` of class `classId` and, unless negative, variant
// `variant` nearest to `ent` in x and z. It skips what EntityFindNearestInList
// skips, except ignoreClass.
Entity* EntityFindNearestInListOfClass(
    Entity* ent, s32 list, s32 classId, s32 variant) {
    s32 best = 0x7FFFFFFF;
    Entity* found = NULL;
    Entity* other;
    VECTOR delta;
    s32 dist;

    for (other = g_EntityLists[list]; other != NULL; other = other->next) {
        EntityData* data;
        s32 dy;

        if (ent == other) {
            continue;
        }
        dy = ent->matrix.t[1] - other->matrix.t[1];
        if (ABS(dy) > SEARCH_HEIGHT) {
            continue;
        }
        data = other->data;
        if ((data->classId != classId) ||
            (data->flags.half[0] & (ENTITY_DEAD | ENTITY_REMOVE))) {
            continue;
        }
        if ((variant >= 0) && (variant != data->variant)) {
            continue;
        }
        delta.vx = other->matrix.t[0] - ent->matrix.t[0];
        delta.vz = other->matrix.t[2] - ent->matrix.t[2];
        dist = ApproxDist2d(delta.vx, delta.vz);
        if (dist < best) {
            best = dist;
            found = other;
        }
    }
    return found;
}

// The entity of `list` (every list for -1) nearest to `ent` in 3D (script op
// 0xA8), of class `classId` and variant `variant`, each ignored when negative.
// Unlike the x-z searches it has no height limit and skips neither the dead
// or removed entities nor `ent`, so `ent` can be its own result.
Entity* EntityFindNearest3d(s32 list, s32 classId, s32 variant, Entity* ent) {
    s32 best = 0x7FFFFFFF;
    Entity* found = NULL;
    Entity* other;
    VECTOR delta;
    s32 dist;
    s32 i;
    s32 end;

    if (list == -1) {
        i = 0;
        end = ENTITY_LIST_COUNT;
    } else {
        i = list;
        end = list + 1;
    }
    for (; i < end; i++) {
        for (other = g_EntityLists[i]; other != NULL; other = other->next) {
            EntityData* data = other->data;

            if ((classId >= 0) && (data->classId != classId)) {
                continue;
            }
            if ((variant >= 0) && (variant != data->variant)) {
                continue;
            }
            delta.vx = other->matrix.t[0] - ent->matrix.t[0];
            delta.vy = other->matrix.t[1] - ent->matrix.t[1];
            delta.vz = other->matrix.t[2] - ent->matrix.t[2];
            dist = ApproxDist3d(&delta);
            if (dist < best) {
                best = dist;
                found = other;
            }
        }
    }
    return found;
}

// A random entity of `list` (every list for -1) of class `classId` and
// variant `variant`, each ignored when negative, or NULL if there is none
// (script op 0xAC). Like EntityFindNearest3d, it does not skip the dead or
// removed ones.
Entity* EntityFindRandom(s32 list, s32 classId, s32 variant) {
    Entity* other;
    EntityData* data;
    s32 count;
    s32 total;
    s32 i;
    s32 end;

    if (list == -1) {
        i = 0;
        end = ENTITY_LIST_COUNT;
    } else {
        i = list;
        end = list + 1;
    }
    count = 0;
    for (; i < end; i++) {
        for (other = g_EntityLists[i]; other != NULL; other = other->next) {
            data = other->data;
            if ((classId >= 0) && (data->classId != classId)) {
                continue;
            }
            if ((variant >= 0) && (variant != data->variant)) {
                continue;
            }
            count++;
        }
    }
    if (count == 0) {
        return NULL;
    }
    if (list == -1) {
        i = 0;
        end = ENTITY_LIST_COUNT;
    } else {
        i = list;
        end = list + 1;
    }
    // count is reused for the pick: with a separate local the ROM's copy
    // (`addu $s0, $a3, $zero`) is gone.
    total = count;
    count = RngRange(0, total);
    // Never taken: RngRange stays below `total`.
    if (count == total) {
        count--;
    }
    for (; i < end; i++) {
        for (other = g_EntityLists[i]; other != NULL; other = other->next) {
            data = other->data;
            if ((classId >= 0) && (data->classId != classId)) {
                continue;
            }
            if ((variant >= 0) && (variant != data->variant)) {
                continue;
            }
            if (count-- == 0) {
                return other;
            }
        }
    }
    return NULL;
}

// The first entity of `list` of class `classId` and, unless negative, variant
// `variant`, or NULL (script op 0x9D, LevelLogicFrame).
Entity* EntityListFindClass(s32 list, s32 classId, s32 variant) {
    Entity* ent;

    for (ent = g_EntityLists[list]; ent != NULL; ent = ent->next) {
        EntityData* data = ent->data;

        if ((data->classId == classId) &&
            ((variant < 0) || (variant == data->variant))) {
            return ent;
        }
    }
    return NULL;
}
