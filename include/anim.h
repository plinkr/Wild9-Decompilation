// SPDX-License-Identifier: AGPL-3.0-or-later

// The anim module (src/game/anim.c): the KXPS animation player. Once per
// logic frame it steps every entity through its current clip and poses its
// parts from the frame's part records, blended by the handwritten helpers of
// the blend module.

#ifndef WILD9_ANIM_H
#define WILD9_ANIM_H

#include "types.h"
#include "decomp.h"

// EntityData.animFlags. Past an end of the clip the position is clamped; then
// ANIM_PING_PONG reverses the speed, else ANIM_LOOP wraps to the other end.
// EntityAnimTick sets ANIM_ENDED while the next position is past the last
// frame or not above 0, so also at rest on frame 0.
#define ANIM_LOOP 0x1
#define ANIM_PING_PONG 0x2
#define ANIM_ENDED 0x80

void EntityAnimTick(Entity* ent);
void EntityListsAnimTick(void);

#endif
