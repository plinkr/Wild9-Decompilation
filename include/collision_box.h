// SPDX-License-Identifier: AGPL-3.0-or-later

// The collision_box module (src/game/collision_box.c): the collision box
// lists of the entities and their debug draw. Each logic frame empties them
// and refills them, with boxes from world's pool, from the entities'
// animation frames, scripts and natives.

#ifndef WILD9_COLLISION_BOX_H
#define WILD9_COLLISION_BOX_H

#include "types.h"
#include "decomp.h"

void EntityListsFrameReset(void);
void CollisionModelBoxTransform(Entity* ent, KxpsBox* rec, CollisionBox* box);
void CollisionAddModelBoxes(void);
CollisionBox* CollisionBoxAdd(EntityData* data, s32* pos, KxpsBox* rec);
void EntityBoxesDraw(Entity* ent);

#endif
