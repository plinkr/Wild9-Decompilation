// SPDX-License-Identifier: AGPL-3.0-or-later

// The collision module (src/game/collision.c): CollisionPass, which
// LevelLogicFrame runs, tests the boxes (BOX_* in decomp.h) of fixed pairs of
// entity lists and fires an event on both entities of each overlap.

#ifndef WILD9_COLLISION_H
#define WILD9_COLLISION_H

#include "types.h"
#include "decomp.h"

void CollisionPass(void);
void CollisionTestLists(s32 type, s32 list, s32 otherType, s32 otherList);
void CollisionTestEntityPair(
    s32 type, Entity* ent, s32 otherType, Entity* other);
s32 AabbOverlap(Aabb* a, Aabb* b);

#endif
