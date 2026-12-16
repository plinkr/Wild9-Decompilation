// SPDX-License-Identifier: AGPL-3.0-or-later

// The sprite module (src/game/sprite.c): a frame of a sheet of g_SpriteTable
// drawn as a quad in the world or on screen (Sprite, in decomp.h), the
// entities' shadows, and the particles' update, animation and draw.

#ifndef WILD9_SPRITE_H
#define WILD9_SPRITE_H

#include "types.h"
#include "decomp.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"

// The modes of MatrixRotScale.
#define MATRIX_ROT_X 1
#define MATRIX_ROT_Z 2
#define MATRIX_SCALE 3
#define MATRIX_SCALE_XY 4

void EntityShadowsDraw(void);
void MatrixRotScale(MATRIX* m, s32 mode, s32 a, s32 b);
s32 SpriteDraw(Sprite* sprite, MATRIX* m, POLY_FT4* prim);
void ParticlesUpdateDraw(void);
void ParticlesTickFrames(void);
s32 SpriteTickFrame(Sprite* sprite);
s32 SpriteInit(Sprite* sprite, s32 index);

#endif
