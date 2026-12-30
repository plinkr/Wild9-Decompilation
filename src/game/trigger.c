// SPDX-License-Identifier: AGPL-3.0-or-later
// The trigger module (SpawnPointsClear to SpawnPointFindUnspawned): see
// trigger.h.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "gte.h"
#include "camera.h"
#include "path.h"
#include "world.h"
#include "heap.h"
#include "cdd.h"
#include "actor.h"
#include "entity_event.h"
#include "trigger.h"

SpawnPointList* g_SpawnPoints = NULL;
static SpawnPoint* s_SavedSpawnPoints = NULL;

void SpawnPointsClear(void) {
    g_SpawnPoints = NULL;
    s_SavedSpawnPoints = NULL;
}

// Copies everything but the link and the entity, which stay those of `dst`.
void SpawnPointCopy(SpawnPoint* dst, SpawnPoint* src) {
    SpawnPoint* next = dst->next;
    Entity* ent = dst->entity;

    MemMove(dst, src, sizeof(SpawnPoint));
    dst->next = next;
    dst->entity = ent;
}

// Nothing calls it. Of the two, only the GENX with id 20 exists in the USA
// W9.CDD.
s32 func_8004B2A8(SpawnPoint* node) {
    if (node->classId == ACTOR_CLASS_GENX && (u8)node->id == 20) {
        return 1;
    }

    if (node->classId == ACTOR_CLASS_GEARGUY && (u8)node->id == 100) {
        return 1;
    }
    return 0;
}

// Back to the last checkpoint (SpawnPointsSave) or the start of the level:
// every actor goes but Wex and, when no spawn point owns them, the STARTUP_CODE
// and the HELP variants past 0. SpawnPointsUpdate then creates those of the
// points again. A SPAWN_DYNAMIC point no checkpoint saved goes too.
//! @bug g_SpawnPoints is not checked, here nor in SpawnPointsSave,
//! EntityAddSpawnPoint and SpawnPointFindUnspawned, as the natives do: with no
//! TRIG chunk loaded the list is read from address 0x10.
void SpawnPointsRestore(void) {
    SpawnPoint* saved = s_SavedSpawnPoints;
    SpawnPoint** link = &g_SpawnPoints->head;
    SpawnPoint* node;
    Entity* ent;
    Entity* next;
    EntityData* data;
    s32 i;

    for (node = g_SpawnPoints->head; node != NULL; node = node->next) {
        if (node->entity != NULL && node->classId != ACTOR_CLASS_WEX) {
            ActorUnlinkAndFree(node->entity);
            node->entity = NULL;
        }
        if (node->flags & SPAWN_DYNAMIC) {
            // Set in the copy only once SpawnPointsSave has written it.
            if (node[1].flags & SPAWN_DYNAMIC) {
                SpawnPointCopy(node, node + 1);
            } else {
                *link = node->next;
                //! @bug The loop then reads `next` from the freed block, here
                //! and in SpawnPointsSave and SpawnPointsUpdate. HeapFree
                //! leaves its contents, so nothing goes wrong.
                HeapFree(node);
                g_SpawnPoints->count--;
                continue;
            }
        } else {
            if (!(node->flags & SPAWN_NO_RESTORE)) {
                SpawnPointCopy(node, saved);
            }
            saved++;
        }
        *link = node;
        link = &node->next;
    }
    for (i = 0; i < ENTITY_LIST_COUNT; i++) {
        for (ent = g_EntityLists[i]; ent != NULL; ent = next) {
            data = ent->data;
            next = ent->next;
            // Separate tests: GCC folds `!= 2 && != 1` into one range check.
            if (data->classId == ACTOR_CLASS_WEX) {
                continue;
            }
            if (data->classId == ACTOR_CLASS_STARTUP_CODE) {
                continue;
            }
            if (data->classId != ACTOR_CLASS_HELP || data->variant == 0) {
                ActorUnlinkAndFree(ent);
            }
        }
    }
}

// A SPAWN_DYNAMIC point that is done is freed: no restore will need it.
void SpawnPointsSave(void) {
    SpawnPoint* saved = s_SavedSpawnPoints;
    SpawnPoint** link = &g_SpawnPoints->head;
    SpawnPoint* node;

    for (node = g_SpawnPoints->head; node != NULL; node = node->next) {
        if (node->flags & SPAWN_DYNAMIC) {
            if (node->flags & SPAWN_DONE) {
                *link = node->next;
                HeapFree(node);
                g_SpawnPoints->count--;
                continue;
            }
            SpawnPointCopy(node + 1, node);
        } else {
            SpawnPointCopy(saved, node);
            saved++;
        }
        *link = node;
        link = &node->next;
    }
}

// Links the records of a TRIG chunk whose class is loaded into `list->head`,
// counts the level's enemies and saves the list. Wex and the BACKGROUND are
// created here and stay out of it.
void SpawnPointsInit(SpawnPointList* list) {
    PathState state;
    SpawnPoint** link;
    SpawnPoint* node;
    SpawnPoint* saved;
    VcibRecord* rec;
    Entity* ent;
    EntityData* data;
    s32 count;
    s32 i;

    if (list == NULL) {
        return;
    }
    PathStateInit(&state, g_Paths);
    count = 0;
    link = &list->head;
    for (i = list->count, node = list->points; i != 0; i--, node++) {
        node->step <<= 4;
        if ((node->flags & SPAWN_ON_PATH) && node->x == 0 && node->z == 0) {
            state.path = state.paths + node->pathIndex;
            state.point = node->point;
            state.step = node->step;
            PathPointEval(&state);
            node->x = state.pathX >> 12;
            // Not `+=`: the operand order picks the addu registers.
            node->y = (state.groundY >> 12) + node->y;
            node->z = state.pathZ >> 12;
        }
        if (node->flags & SPAWN_DISABLED) {
            continue;
        }
        rec = ActorClassVcibEntry(node->classId, node->variant);
        if (rec == NULL) {
            continue;
        }
        node->viewMarginX = rec->viewMarginX;
        node->viewTop = rec->viewTop;
        node->viewBottom = rec->viewBottom;
        node->viewDepth = rec->viewDepth;
        // What the level holds. A GENX, which makes enemies, counts as three.
        switch (node->classId) {
        case ACTOR_CLASS_EXTRA_LIFE:
            if (node->variant == EXTRA_LIFE_GEAR) {
                g_ScriptGlobals.vars.gearsInLevel++;
            }
            break;
        case ACTOR_CLASS_CRATEV:
            g_ScriptGlobals.vars.gearsInLevel += 5;
            break;
        case ACTOR_CLASS_CRATEX:
            g_ScriptGlobals.vars.gearsInLevel += 10;
            break;
        case ACTOR_CLASS_MIDBOSS:
            if (!(node->id & 0x100)) {
                g_ScriptGlobals.vars.enemyCount++;
            }
            break;
        case ACTOR_CLASS_FGENX:
        case ACTOR_CLASS_FILBERT:
        case ACTOR_CLASS_BIGEGM:
            if (node->variant == 0) {
                g_ScriptGlobals.vars.enemyCount++;
            }
            break;
        case ACTOR_CLASS_FGRUNT:
        case ACTOR_CLASS_GRUNTB:
        case ACTOR_CLASS_GRUNTH:
        case ACTOR_CLASS_GRUNTF:
        case ACTOR_CLASS_GRUNTST:
        case ACTOR_CLASS_GEARGUY:
        case ACTOR_CLASS_BIGYELLOWGRUNT:
        case ACTOR_CLASS_GRUNTLGM:
            g_ScriptGlobals.vars.enemyCount++;
            break;
        case ACTOR_CLASS_GENX:
            g_ScriptGlobals.vars.enemyCount += 3;
            break;
        }
        if (node->classId == ACTOR_CLASS_WEX) {
            node->next = NULL;
            if (g_PlayerEntity == NULL) {
                node->entity = ActorCreate(node->classId, 0);
                if (node->entity != NULL) {
                    ent = node->entity;
                    data = ent->data;
                    g_PlayerEntity = ent;
                    data->props.flags |=
                        PROPS_COLLIDABLE | PROPS_ON_PATH |
                        PROPS_SURFACE_PHYSICS | PROPS_PATH_YAW |
                        PROPS_BUILD_MATRIX | PROPS_TURN_SCALED;
                    g_PlayerData = data;
                    PathPlace(&data->pathState, node->pathIndex, node->point,
                              node->step);
                    data->pathState.y = ent->matrix.t[1] = FIXED(node->y);
                    if (((data->pathState.x - data->pathState.pathX) |
                         (data->pathState.y - data->pathState.groundY) |
                         (data->pathState.z - data->pathState.pathZ)) == 0) {
                        data->props.flags |= PROPS_ON_GROUND;
                    }
                }
            }
        } else if (node->classId == ACTOR_CLASS_BACKGROUND) {
            node->next = NULL;
            node->entity = ActorCreate(node->classId, 0);
            if (node->entity != NULL) {
                ent = node->entity;
                ent->flagsKind.half[0] |= ACTOR_AT_CAMERA;
            }
        } else {
            *link = node;
            link = &node->next;
            count++;
        }
    }
    *link = NULL;
    if (count == 0) {
        count = 1;
    }
    //! @bug Not checked: with the heap full the copies go to address 0.
    s_SavedSpawnPoints = saved = HeapAlloc(count * sizeof(SpawnPoint));
    for (node = g_SpawnPoints->head; node != NULL; node = node->next) {
        SpawnPointCopy(saved, node);
        saved++;
    }
}

// From `data` to the spawn point, or to `other` when `node` is NULL, in whole
// units: the largest axis + 5/16 of the middle one + 1/4 of the smallest.
s32 EntityDistanceApprox(
    EntityData* data, SpawnPoint* node, EntityData* other) {
    s32 x;
    s32 y;
    s32 z;
    s32 tmp;

    if (node != NULL) {
        x = (data->pathState.x >> 12) - node->x;
        if (x < 0) {
            x = -x;
        }
        y = (data->pathState.y >> 12) - node->y;
        if (y < 0) {
            y = -y;
        }
        z = (data->pathState.z >> 12) - node->z;
        if (z < 0) {
            z = -z;
        }
    } else {
        x = (data->pathState.x >> 12) - (other->pathState.x >> 12);
        if (x < 0) {
            x = -x;
        }
        y = (data->pathState.y >> 12) - (other->pathState.y >> 12);
        if (y < 0) {
            y = -y;
        }
        z = (data->pathState.z >> 12) - (other->pathState.z >> 12);
        if (z < 0) {
            z = -z;
        }
    }
    if (z < y) {
        if (x < z) {
            tmp = z;
            z = y;
            y = tmp;
        } else if (y < x) {
            tmp = z;
            z = x;
            x = tmp;
        } else {
            tmp = z;
            z = y;
            y = x;
            x = tmp;
        }
    } else if (z < x) {
        tmp = z;
        z = x;
        x = y;
        y = tmp;
    } else if (y < x) {
        tmp = y;
        y = x;
        x = tmp;
    }
    return z + ((y * 5) >> 4) + (x >> 2);
}

// Projects a world position in whole units with the matrix `m` into `scr`. In
// two 15 bit halves: the GTE's vectors are 16 bits.
#define PROJECT_POINT(px, py, pz)                                              \
    {                                                                          \
        hi.vx = (px) >> 15;                                                    \
        hi.vy = (py) >> 15;                                                    \
        hi.vz = (pz) >> 15;                                                    \
        gte_ldlvl(&hi);                                                        \
        gte_rtir_sf0();                                                        \
        lo.vx = (px) & 0x7FFF;                                                 \
        lo.vy = (py) & 0x7FFF;                                                 \
        lo.vz = (pz) & 0x7FFF;                                                 \
        gte_stlvnl(&hi);                                                       \
        gte_ldlvl(&lo);                                                        \
        gte_rtir();                                                            \
        hi.vx <<= 3;                                                           \
        hi.vy <<= 3;                                                           \
        hi.vz <<= 3;                                                           \
        gte_stlvnl(&lo);                                                       \
        hi.vx += lo.vx;                                                        \
        hi.vy += lo.vy;                                                        \
        hi.vz += lo.vz;                                                        \
        hi.vx += m.t[0];                                                       \
        hi.vy += m.t[1];                                                       \
        hi.vz += m.t[2];                                                       \
        gte_SetTransVector(&hi);                                               \
        gte_ldv0(&origin);                                                     \
        gte_rtps();                                                            \
        gte_stsxy(&scr.x);                                                     \
        gte_stlvnl2(&scr.z);                                                   \
    }

// Once per logic frame: creates the actor of each spawn point whose view box
// the camera sees, and asks for the removal of an actor once the camera sees
// neither its spawn point nor the actor. Near vars.spawnCenter (2000 units) a
// point is always active.
void SpawnPointsUpdate(SpawnPointList* list) {
    VECTOR hi;
    MATRIX m;
    ProjectedPoint scr;
    SVECTOR origin;
    VECTOR lo;
    SpawnPoint* node;
    SpawnPoint** link;
    Entity* ent;
    EntityData* data;
    EntityData* center;
    s32 width;
    s32 height;
    s32 sx;
    s32 sy;
    s32 z;

    if (list != NULL) {
        center = NULL;
        //! @bug Nothing clears it when its entity is freed, nor is its
        //! generation checked, as an EntityTarget's is: it can be a free or
        //! reused node.
        // In `ent`: a local of its own changes the registers.
        ent = g_ScriptGlobals.vars.spawnCenter;
        if (ent != NULL) {
            center = ent->data;
        }
        m = *g_CameraMatrix;
        origin.vx = 0;
        origin.vy = 0;
        origin.vz = 0;
        width = g_Screen.width;
        height = g_Screen.height;
        gte_SetRotMatrix(&m);
        link = &list->head;
        for (node = list->head; node != NULL; node = node->next) {
            if (node->flags & SPAWN_DONE) {
                *link = node;
                link = &node->next;
                continue;
            }
            ent = node->entity;
            data = NULL;
            if (ent != NULL) {
                data = ent->data;
            }
            if (data != NULL && (data->flags.half[0] & ENTITY_REMOVE)) {
                EntityFireEvent(data, ENTITY_EVENT_REMOVE);
                ActorUnlinkAndFree(ent);
                node->entity = NULL;
                //! @bug Read after the entity went back to the pool.
                //! EntityPoolFree leaves the flags, so nothing goes wrong.
                if (data->flags.half[0] & ENTITY_NO_RESPAWN) {
                    if ((node->flags & SPAWN_DYNAMIC) &&
                        !(node[1].flags & SPAWN_DYNAMIC)) {
                        list->count--;
                        HeapFree(node);
                        continue;
                    }
                    node->flags |= SPAWN_DONE;
                }
                *link = node;
                link = &node->next;
                continue;
            }
            *link = node;
            link = &node->next;
            if ((node->flags & SPAWN_ALWAYS) ||
                (center != NULL &&
                 (EntityDistanceApprox(center, node, NULL) < 2000 ||
                  (data != NULL &&
                   EntityDistanceApprox(center, NULL, data) < 2000)))) {
                goto activate;
            }
            PROJECT_POINT(node->x, node->y, node->z);
            sx = scr.x + node->viewMarginX;
            sy = scr.y - node->viewTop;
            z = scr.z + 4096;
            if ((u32)sx < (width + node->viewMarginX * 2) &&
                (u32)sy < (height + (node->viewBottom - node->viewTop)) &&
                (u32)z < (node->viewDepth + 4096)) {
            activate:
                if (node->entity == NULL) {
                    ent = ActorCreate(node->classId, node->variant);
                    if (ent != NULL) {
                        node->entity = ent;
                        data = ent->data;
                        data->spawnPoint = node;
                        data->flags.half[0] |= ENTITY_HAS_SPAWN_POINT;
                        data->viewMarginX = node->viewMarginX;
                        data->viewTop = node->viewTop;
                        data->viewBottom = node->viewBottom;
                        data->viewDepth = node->viewDepth;
                        if ((node->flags & SPAWN_ON_PATH) &&
                            node->pathIndex >= 0) {
                            data->props.flags |= PROPS_ON_PATH;
                            PathPlace(&data->pathState, node->pathIndex,
                                      node->point, node->step);
                            ent->matrix.t[0] = data->pathState.x;
                            ent->matrix.t[2] = data->pathState.z;
                        } else {
                            data->props.flags &= ~PROPS_ON_PATH;
                            data->pathState.x = ent->matrix.t[0] =
                                FIXED(node->x);
                            data->pathState.z = ent->matrix.t[2] =
                                FIXED(node->z);
                        }
                        data->pathState.y = ent->matrix.t[1] = FIXED(node->y);
                        data->props.rot[0].target = data->props.rot[0].angle =
                            node->rotX;
                        data->props.rot[1].target = data->props.rot[1].angle =
                            node->rotY;
                    }
                }
            } else if (data != NULL) {
                if (!(data->flags.half[0] & (ENTITY_HELD | ENTITY_NO_CULL)) &&
                    (g_ScriptGlobals.vars.cullHolds == 0 ||
                     !(data->flags.half[0] & ENTITY_HOLD_CULL)) &&
                    !(data->props.flags & PROPS_CONTACT_ABOVE)) {
                    PROJECT_POINT(
                        ent->matrix.t[0] >> 12, ent->matrix.t[1] >> 12,
                        ent->matrix.t[2] >> 12);
                    sx = scr.x + data->viewMarginX;
                    sy = scr.y - data->viewTop;
                    z = scr.z - 64;
                    if ((u32)sx >= (width + data->viewMarginX * 2) ||
                        (u32)sy >=
                            (height + (data->viewBottom - data->viewTop)) ||
                        (u32)z >= data->viewDepth) {
                        data->flags.half[0] |= ENTITY_REMOVE;
                    }
                }
            }
        }
        *link = NULL;
    }
}

// For an entity with no spawn point: one of its own, followed by its saved
// copy, whose flags stay 0 until SpawnPointsSave writes it. The place is not
// set here: ScriptOpEditSpawnPoint, the only caller, fills it.
void EntityAddSpawnPoint(Entity* ent) {
    EntityData* data = ent->data;
    SpawnPoint* node = data->spawnPoint;

    if (node == NULL) {
        node = HeapAlloc(sizeof(SpawnPoint) * 2);
        if (node != NULL) {
            data->spawnPoint = node;
            data->flags.half[0] |= ENTITY_HAS_SPAWN_POINT;
            node->next = g_SpawnPoints->head;
            g_SpawnPoints->head = node;
            g_SpawnPoints->count++;
            node->id = 0;
            node->entity = ent;
            node->classId = data->classId;
            node->variant = data->variant;
            node->flags = SPAWN_ON_PATH | SPAWN_DYNAMIC;
            node->viewMarginX = data->viewMarginX;
            node->viewTop = data->viewTop;
            node->viewBottom = data->viewBottom;
            node->viewDepth = data->viewDepth;
            node->rotX = 0;
            node->rotY = 0;
            node[1].flags = 0;
        }
    }
}

// The first of the class with no entity, or NULL.
SpawnPoint* SpawnPointFindUnspawned(s32 classId) {
    SpawnPoint* node = g_SpawnPoints->head;

    while (node != NULL && (node->entity != NULL || node->classId != classId)) {
        node = node->next;
    }
    return node;
}
