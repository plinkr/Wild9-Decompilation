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

// Slots of g_SpriteTable, with the same picture in every level, except
// SHEET_BACKGROUND.
enum {
    SHEET_FONT = 0x0, // without the accented letters
    SHEET_EXPLOSION = 0x1,
    SHEET_FIREBALL = 0x2,
    SHEET_WHITE_PUFF = 0x3, // opaque specks that drift back and thin out
    SHEET_DUST = 0x4,       // dark specks that drift back along the ground
    SHEET_SPARK = 0xE,
    SHEET_RING = 0xF,
    SHEET_BURST = 0x11,       // a blob that flies apart in drops
    SHEET_BOLT_FLASH = 0x12,  // where PointGroundBolt's bolt starts
    SHEET_BOLT_IMPACT = 0x13, // where it meets the ground
    SHEET_GLOW = 0x1C,
    SHEET_BEAM = 0x1E,
    SHEET_PAUSE_MENU = 0x26, // its frames are PAUSE_FRAME_*
    SHEET_IRIS = 0x2B,
    SHEET_BEAM_RED = 0x2E,
    SHEET_BACKGROUND = 0x2F, // changes with the block of W9.CDD
    SHEET_SMOKE_PUFF = 0x35, // added to the screen; it breaks up into wisps
    SHEET_LGM = 0x38,        // the little green man, class LGM's own sprite
    SHEET_BEAM_CABLE = 0x3A, // while Wex hangs from a GRAB_SWING actor
    SHEET_FLAME = 0x3D,
    SHEET_SMOKE = 0x3F,     // subtracted from the screen
    SHEET_DARK_GLOW = 0x45, // the picture of SHEET_GLOW, subtracted
    SHEET_BUBBLE = 0x52,
    SHEET_TEXT_BOX_FIGURE = 0x54,
    SHEET_TEXT_BOX_FRAME = 0x55,
    SHEET_FONT_ACCENTS = 0x56,
    SHEET_LOADING_PROMPT = 0x58, // "Press X to start"
    SHEET_LOADING = 0x59,        // the text and its shadow, for each language
    SHEET_DEMO = 0x5B            // "DEMO", a frame for each language
};

extern SpriteTableEntry g_SpriteTable[SPRITE_TABLE_SIZE];

void SpriteTableClear(void);
void SpriteSheetRelocate(SpriteSheet* sheet);
void SpriteTableRegister(SpriteSheet* sheet);
void func_80026338(void);
void SpriteTableTickFrames(void);

#endif
