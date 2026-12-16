// SPDX-License-Identifier: AGPL-3.0-or-later

// The sprite table module (src/game/sprite_table.c): the FR2D sheets of the
// loaded level by slot, which the fonts, the background layers, the sprites
// and the particles draw their frames from.

#ifndef WILD9_SPRITE_TABLE_H
#define WILD9_SPRITE_TABLE_H

#include "types.h"
#include "decomp.h"

#define SPRITE_TABLE_SIZE 160

// A slot of g_SpriteTable: the sheet registered there, or NULL, and a frame
// index SpriteTableTickFrames advances once per game frame; nothing reads it.
typedef struct {
    SpriteSheet* sheet; /* 0x0 */
    s32 frame;          /* 0x4 */
} SpriteTableEntry;

extern SpriteTableEntry g_SpriteTable[SPRITE_TABLE_SIZE];

void SpriteTableClear(void);
void SpriteSheetRelocate(SpriteSheet* sheet);
void SpriteTableRegister(SpriteSheet* sheet);
void func_80026338(void);
void SpriteTableTickFrames(void);

#endif
