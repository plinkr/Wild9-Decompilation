// SPDX-License-Identifier: AGPL-3.0-or-later

// The world module (src/game/world.c): drawing the meshes of the world and of
// the entities, placing and drawing the entity lists, the collision box pool,
// the entity allocator and the script's entity selector.

#ifndef WILD9_WORLD_H
#define WILD9_WORLD_H

#include "types.h"
#include "decomp.h"
#include "psyq/libgte.h"

// g_CollisionBoxPool holds every entity's boxes for one logic frame
// (CollisionPoolReset empties it).
#define COLLISION_POOL_SIZE 240

extern s16 g_DbgPolyCounter;
extern s16 g_DbgModelsOnScreen;
extern s16 g_DbgModelsProcessed;
extern CollisionBox* g_CollisionBoxNext;
extern Entity* g_PlayerEntity;
extern u32 g_CollisionBoxCount;

void* WorldRenderModel(void* prim, MeshNode* model, u8* mrg);
void MatrixComposeLight(MATRIX* m0, MATRIX* m1, MATRIX* out);
void MatrixCompose(MATRIX* m0, MATRIX* m1, MATRIX* out);
void EntityPartsDraw(Entity* list, MATRIX* view);
void EntityListDraw(Entity* list, MATRIX* m);
void EntityListsDraw(void);
void EntityUpdateTransform(Entity* ent);
void CollisionPoolReset(void);
void EntityInit(Entity* ent);
Entity* EntityAlloc(void);

// The entities ScriptSelectEntity returns, by the selector a script gives:
// the entity itself, its target (NULL once the target's generation changed),
// its contact, parent or held actor, the last actor a script or a weapon
// spawned (g_SpawnedActor) and Wex; another selector gives NULL.
enum {
    SELECT_SELF,
    SELECT_TARGET,
    SELECT_CONTACT,
    SELECT_PARENT,
    SELECT_HELD,
    SELECT_SPAWNED,
    SELECT_PLAYER
};

// EntityCopyTransform's flag: `dst` keeps its height.
#define TRANSFORM_KEEP_HEIGHT 0x1

Entity* ScriptSelectEntity(Entity* ent, s32 which);
void EntityCopyTransform(Entity* src, Entity* dst, s32 flags);

#endif
