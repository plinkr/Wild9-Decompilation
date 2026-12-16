// SPDX-License-Identifier: AGPL-3.0-or-later

// The solid module (src/game/solid.c): an entity's collision box made solid
// for another entity, with a flat or a rounded top, plus ApproxDist3d and
// SignedDist2d.

#ifndef WILD9_SOLID_H
#define WILD9_SOLID_H

#include "types.h"
#include "decomp.h"
#include "psyq/libgte.h"

s32 ApproxDist3d(VECTOR* v);
s32 SignedDist2d(VECTOR* a, VECTOR* b, s32 angle);
s32 EntitySolidCollide(Entity* solid, Entity* other, s32 top, s32 bottom);
void EntitySolidFlat(Entity* solid, Entity* other);
void EntitySolidDome(Entity* solid, Entity* other);

#endif
