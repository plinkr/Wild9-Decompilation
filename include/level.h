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
#define LEVEL_THANKS_SCREEN 15     // "Thank you for playing Wild 9"
#define LEVEL_TEAM_GREEN_SCREEN 17 // the logo "Team Green"
#define LEVEL_LAST 24              // the ending follows it
#define LEVEL_LEGAL_SCREEN 40      // the copyright notice
#define LEVEL_MAIN_MENU 41
#define LEVEL_CONTINUE_SCREEN 43
#define LEVEL_RESULTS_SCREEN 44

// One of the 45 entries of s_LevelTable, indexed by level number.
// `blocks` are the W9.CDD entries LevelLoad loads in order (0: none; 0x17 and
// -2 stand for their copy in g_ScriptGlobals.vars.language), `screenBlocks` the
// loading screen image of each language (LevelLoadingScreen), and
// `replayBlock` the entry LevelLoad reads for PadReplaySetBuffer when
// g_PadReplayMode is PAD_REPLAY_PLAY.
typedef struct {
    s16 blocks[6];       /* 0x00 */
    s16 screenBlocks[5]; /* 0x0C */
    s16 replayBlock;     /* 0x16 */
    s32 flags;           /* 0x18 */
} LevelTableEntry;

// LevelTableEntry.flags bits. Level 13 also has 0x10, which nothing reads.
#define LEVEL_ENTRY_WIDE 0x1 // a 512 pixel wide display, else 320
// A loading screen without the level's name, held 300 frames or, from frame
// 150, until start is pressed.
#define LEVEL_ENTRY_TIMED_SCREEN 0x2
#define LEVEL_ENTRY_RESULTS 0x4   // LevelLoad sets LEVEL_RESULT_RESULTS
#define LEVEL_ENTRY_NO_SKIP 0x8   // start does not end the timed screen
#define LEVEL_ENTRY_BIG_POOL 0x20 // 60 entities instead of 50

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
