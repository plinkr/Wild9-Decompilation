// SPDX-License-Identifier: AGPL-3.0-or-later
// The actor module (EntityPoolInit to EntityListUnlink): see actor.h.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "heap.h"
#include "particle.h"
#include "physics.h"
#include "path.h"
#include "actor.h"
#include "anim.h"
#include "entity_script.h"

s32 g_EntityPoolSize;
Entity* g_FreeEntities;
s16 D_80077A64;
s32 g_EntityGeneration;
Entity* g_EntityPool;
ActorClass* g_ActorClasses[ACTOR_CLASS_COUNT];
Entity* g_EntityLists[ENTITY_LIST_COUNT];
Entity* g_EntityListTails[ENTITY_LIST_COUNT];

// The level's entity pool: `count` free nodes, then their EntityData, in one
// heap block. Also empties the entity lists and the class table.
void EntityPoolInit(s32 count) {
    Entity* ent;
    EntityData* data;
    s32 i;

    g_EntityPoolSize = count;
    ent = HeapAlloc(count * (sizeof(Entity) + sizeof(EntityData)));
    g_EntityPool = ent;
    g_FreeEntities = ent;
    g_EntityGeneration = 1;
    data = (EntityData*)(ent + g_EntityPoolSize);
    for (i = 0; i < g_EntityPoolSize; i++) {
        ent->next = ent + 1;
        ent->prev = ent - 1;
        ent->data = data;
        ent++;
        data->generation = 0;
        data++;
    }
    //! @bug HeapAlloc's result is not checked: it is NULL for a count of 0, and
    //! this store then goes to address -0x4C and the next to address 0 (with a
    //! full heap the loop also writes from address 0). The callers pass 10, 50
    //! or 60.
    ent[-1].next = NULL;
    g_EntityPool->prev = NULL;
    for (i = 0; i < ENTITY_LIST_COUNT; i++) {
        g_EntityLists[i] = NULL;
        g_EntityListTails[i] = NULL;
    }
    for (i = ACTOR_CLASS_COUNT - 1; i >= 0; i--) {
        g_ActorClasses[i] = NULL;
    }
    D_80077A64 = 0;
}

// The class of an ENT2 record, stored in its slot of g_ActorClasses. An id out
// of range becomes 0, in the record too; that, or a slot already taken,
// increments g_ErrorCount, and the new class replaces the old. NULL when the
// heap is full.
ActorClass* ActorClassCreate(Ent2Record* rec) {
    ActorClass* actorClass;
    s32 meshCount;

    if (rec->classId >= ACTOR_CLASS_COUNT) {
        rec->classId = 0;
        g_ErrorCount++;
    }
    meshCount = rec->meshCount;
    if (meshCount > ACTOR_CLASS_MESH_MAX) {
        meshCount = ACTOR_CLASS_MESH_MAX;
    }
    if (g_ActorClasses[rec->classId] != NULL) {
        g_ErrorCount++;
    }
    actorClass = HeapAlloc(sizeof(ActorClass));
    if (actorClass == NULL) {
        return NULL;
    }
    g_ActorClasses[rec->classId] = actorClass;
    actorClass->id = rec->classId;
    actorClass->nodeCount = meshCount + 1;
    actorClass->kxps = NULL;
    actorClass->kxpsCount = 0;
    actorClass->vca = NULL;
    actorClass->vcibCount = 0;
    actorClass->vcib = NULL;
    actorClass->texAnims = NULL;
    actorClass->texAnimCount = 0;
    return actorClass;
}

// The first free node, its EntityData given the next generation (never 0);
// NULL when no node is free.
Entity* EntityPoolAlloc(void) {
    Entity* ent = g_FreeEntities;
    EntityData* data;

    if (ent != NULL) {
        data = ent->data;
        g_FreeEntities = ent->next;
        data->generation = g_EntityGeneration;
        g_EntityGeneration++;
        if (g_EntityGeneration == 0) {
            g_EntityGeneration = 1;
        }
        data->beamTrail = NULL;
        data->extraThreads = NULL;
        data->pauseDraw = NULL;
        ent->sprite = NULL;
        ent->parts = NULL;
    }
    return ent;
}

// The entity's generation drops to 0, so no saved EntityTarget matches its
// block any more. It must be out of its list already (ActorUnlinkAndFree).
void EntityPoolFree(Entity* ent) {
    EntityData* data = ent->data;

    data->generation = 0;
    if (data->beamTrail != NULL) {
        HeapFree(data->beamTrail);
    }
    EntityFreeScriptThreadList(data);
    if (ent->sprite != NULL) {
        ParticleFree(ent->sprite);
    }
    if (g_FreeEntities != NULL) {
        g_FreeEntities->prev = ent;
    }
    ent->prev = NULL;
    ent->next = g_FreeEntities;
    g_FreeEntities = ent;
    if (ent->parts != NULL) {
        HeapFree(ent->parts);
    }
}

// The VCIB record `variant` of class `classId`, or NULL (counted in
// g_ErrorCount) when the class is not loaded or either index is out of range.
VcibRecord* ActorClassVcibEntry(u32 classId, u32 variant) {
    ActorClass* actorClass;

    if (classId < ACTOR_CLASS_COUNT) {
        actorClass = g_ActorClasses[classId];
        if ((actorClass != NULL) && (variant < actorClass->vcibCount)) {
            return &actorClass->vcib[variant];
        }
    }
    g_ErrorCount++;
    return NULL;
}

// An actor of class `classId` from its VCIB record `variant`, at the end of
// the list the record names. NULL when the class or record is missing
// (counted in g_ErrorCount), the heap is full or no node is free.
Entity* ActorCreate(s32 classId, u32 variant) {
    ActorClass* actorClass;
    VcibRecord* rec;
    Entity* part;
    Entity* prev;
    Entity* ent;
    EntityData* data;
    EntityProps* props;
    s32 i;

    //! @bug The range check is signed, unlike ActorClassVcibEntry's: a
    //! negative id, which script op 0x3B's 16-bit operand can carry, reads
    //! below g_ActorClasses.
    if ((classId >= ACTOR_CLASS_COUNT) ||
        ((actorClass = g_ActorClasses[classId]) == NULL) ||
        (variant >= actorClass->vcibCount)) {
        g_ErrorCount++;
        return NULL;
    }
    rec = &actorClass->vcib[variant];
    part = NULL;
    if (actorClass->nodeCount >= 2) {
        part = HeapAlloc((actorClass->nodeCount - 1) * sizeof(Entity));
        if (part == NULL) {
            return NULL;
        }
    }
    ent = EntityPoolAlloc();
    if (ent == NULL) {
        if (part != NULL) {
            HeapFree(part);
        }
        return NULL;
    }
    data = ent->data;
    props = &data->props;
    ent->flagsKind.half[1] = ENTITY_KIND_MODEL;
    ent->flagsKind.half[0] = 0;
    ent->parts = part;
    data->flags.half[0] = ENTITY_NEW;
    //! @bug The record's list is not checked: from 15 up EntityListAppend
    //! indexes past both arrays (see ScriptOpSetList).
    data->list = rec->list;
    data->variant = variant;
    data->classId = classId;
    data->dropCount = rec->dropCount;
    data->viewMarginX = rec->viewMarginX;
    data->viewTop = rec->viewTop;
    data->viewBottom = rec->viewBottom;
    data->viewDepth = rec->viewDepth;
    data->clips = actorClass->kxps;
    data->clipCount = actorClass->kxpsCount;
    data->clip = NULL;
    data->animFrame = 0;
    data->lockedParts = 0;
    data->animTime = 0;
    data->animSpeed = 0;
    data->animFlags = ANIM_LOOP;
    for (i = 0; i < 8; i++) {
        data->boxCounts[i] = 0;
    }
    ScriptThreadInit(&data->thread0);
    ScriptThreadInit(&data->thread1);
    ScriptThreadInit(&data->mainThread);
    data->extraThreads = NULL;
    data->thread0.entity = ent;
    data->thread1.entity = ent;
    data->mainThread.entity = ent;
    data->mainThread.unk50 = 1;
    data->thread1.unk50 = 1;
    data->thread0.unk50 = 1;
    data->mainThread.record = rec;
    data->thread1.record = rec;
    data->thread0.record = rec;
    data->thread0.base = actorClass->vca;
    data->thread1.base = actorClass->vca;
    data->mainThread.base = actorClass->vca;
    data->thread1.pc = NULL;
    data->thread0.pc = NULL;
    data->mainThread.pc =
        (rec->scriptEntry != 0xFFFF) ? data->mainThread.base + rec->scriptEntry
                                     : NULL;
    data->texAnims = actorClass->texAnims;
    data->texAnimCount = actorClass->texAnimCount;
    EntityInitFromVcib(props, rec);
    data->target.entity = NULL;
    data->target.savedEntity = 0;
    data->parent = NULL;
    data->held = NULL;
    data->contact = NULL;
    data->spawnPoint = NULL;
    data->ignoreClass = 0xFFFF;
    // Through `data`: props->flags changes the code.
    data->props.flags |= PROPS_ON_PATH;
    PathStateInit(&data->pathState, g_Paths);
    data->pathState.width = props->width;
    data->pathState.height = props->height;
    ent->matrix.m[0][0] = 0x1000;
    ent->matrix.m[1][0] = 0;
    ent->matrix.m[2][0] = 0;
    ent->matrix.m[0][1] = 0;
    ent->matrix.m[1][1] = 0x1000;
    ent->matrix.m[2][1] = 0;
    ent->matrix.m[0][2] = 0;
    ent->matrix.m[1][2] = 0;
    ent->matrix.m[2][2] = 0x1000;
    ent->matrix.t[0] = data->pathState.x;
    ent->matrix.t[1] = data->pathState.y;
    ent->matrix.t[2] = data->pathState.z;
    ent->sprite = NULL;
    data->beamTrail = NULL;
    if (actorClass->nodeCount >= 2) {
        prev = NULL;
        for (i = 0; i < actorClass->nodeCount - 1; i++) {
            part->prev = prev;
            prev = part;
            part->next = part + 1;
            part->parts = NULL;
            part->flagsKind.half[0] = 0;
            part->flagsKind.half[1] = ENTITY_KIND_PART;
            part->data = actorClass->meshes[i];
            part->sprite = NULL;
            part->scaleXY.half[0] = 0x1000;
            part->scaleXY.half[1] = 0x1000;
            part->scaleZ = 0x1000;
            part->rotX = 0;
            part->unk40 = 0;
            part->unk42 = 0;
            part->velX = 0;
            part->velY = 0;
            part->velZ = 0;
            part++;
        }
        part[-1].next = NULL;
    }
    EntityListAppend(ent);
    return ent;
}

Entity* ActorCreateAtParent(Entity* parent, s32 classId, s32 variant) {
    EntityData* parentData = parent->data;
    Entity* ent = ActorCreate(classId, variant);

    if (ent != NULL) {
        EntityData* data = ent->data;

        data->props.facing = parentData->props.facing;
        if (data->props.facing == 1) {
            data->props.facingTarget = 0;
            data->props.facingAngle = 0;
        } else {
            data->props.facingTarget = -0x800;
            data->props.facingAngle = -0x800;
        }
        data->props.flags &= ~PROPS_ON_PATH;
        data->props.flags |= parentData->props.flags & PROPS_ON_PATH;
        PathStateCopy(&parentData->pathState, &data->pathState);
        ent->matrix.t[0] = parent->matrix.t[0];
        ent->matrix.t[1] = parent->matrix.t[1];
        ent->matrix.t[2] = parent->matrix.t[2];
        data->parent = parent;
    }
    return ent;
}

void ActorUnlinkAndFree(Entity* ent) {
    EntityListUnlink(ent);
    EntityPoolFree(ent);
}

void EntityListPrepend(Entity* ent) {
    EntityData* data = ent->data;

    ent->prev = NULL;
    ent->next = g_EntityLists[data->list];
    if (g_EntityLists[data->list] != NULL) {
        g_EntityLists[data->list]->prev = ent;
    }
    g_EntityLists[data->list] = ent;
    if (g_EntityListTails[data->list] == NULL) {
        g_EntityListTails[data->list] = ent;
    }
}

void EntityListAppend(Entity* ent) {
    EntityData* data = ent->data;

    ent->prev = g_EntityListTails[data->list];
    ent->next = NULL;
    if (g_EntityListTails[data->list] != NULL) {
        g_EntityListTails[data->list]->next = ent;
    }
    g_EntityListTails[data->list] = ent;
    if (g_EntityLists[data->list] == NULL) {
        g_EntityLists[data->list] = ent;
    }
}

void EntityListUnlink(Entity* ent) {
    EntityData* data = ent->data;
    Entity* prev = ent->prev;
    Entity* next = ent->next;

    if (prev != NULL) {
        prev->next = next;
    }
    if (next != NULL) {
        next->prev = prev;
    }
    if (g_EntityLists[data->list] == ent) {
        g_EntityLists[data->list] = next;
    }
    if (g_EntityListTails[data->list] == ent) {
        g_EntityListTails[data->list] = prev;
    }
}
