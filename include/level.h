// SPDX-License-Identifier: AGPL-3.0-or-later

// The level module (src/game/level.c): the level table, the loading screen,
// loading a level from W9.IDX and W9.CDD, and the level's logic frame.

#ifndef WILD9_LEVEL_H
#define WILD9_LEVEL_H

#include "types.h"
#include "decomp.h"

// The levels of s_LevelTable; LevelLoad leaves g_ScriptGlobals.vars.nextLevel
// at the main menu.
#define LEVEL_COUNT 45
#define LEVEL_MAIN_MENU 41

// One of the 45 entries of s_LevelTable, indexed by level number.
// `blocks` are the W9.CDD entries LevelLoad loads in order (0: none; 0x17 and
// -2 stand for their copy in g_ScriptGlobals.vars.language), `screenBlocks` the
// loading screen image of each language (LevelLoadingScreen), and
// `replayBlock` the entry LevelLoad reads for PadReplaySetBuffer when
// g_PadReplayMode is 2.
// `flags`: 0x1 a 512 pixel wide display (else 320); 0x2 a loading screen
// without the level name, held 300 frames or, from frame 150, until button
// 0x20000000; 0x8 with 0x2, held 300 frames whatever the buttons; 0x4 sets
// g_ScriptGlobals.vars.levelResult to 2; 0x20 60 entities instead of 50.
typedef struct {
    s16 blocks[6];       /* 0x00 */
    s16 screenBlocks[5]; /* 0x0C */
    s16 replayBlock;     /* 0x16 */
    s32 flags;           /* 0x18 */
} LevelTableEntry;

// SPRT and texture page SpriteFrameDraw allocates (0x1C bytes) and links in
// the ordering table.
typedef struct {
    SPRT sprt;      /* 0x00 */
    DR_TPAGE tpage; /* 0x14 */
} SpritePrim;

// Screen sized quad and texture page ScreenFlashDraw allocates (0x20 bytes).
typedef struct {
    POLY_F4 poly;   /* 0x00 */
    DR_TPAGE tpage; /* 0x18 */
} ScreenFlashPrim;

extern Entity* g_CameraEntity;

void SpriteFrameDraw(s32 x, s32 y, u32 sheet, s32 index);
s32 LevelLoadingScreen(void);
s32 LevelLoad(void);
void ScreenFlashDraw(void);
void EntityListsPauseDraw(void);
s32 LevelLogicFrame(void);

#endif
