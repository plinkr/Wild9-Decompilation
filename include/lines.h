// SPDX-License-Identifier: AGPL-3.0-or-later

// The line module (src/game/lines.c): wireframe boxes and line segments, as
// LINE_F4 and LINE_F2 primitives in slot 10 of the current ordering table.

#ifndef WILD9_LINES_H
#define WILD9_LINES_H

#include "types.h"
#include "decomp.h"

// Screen point as the GTE stores it (`swc2 $14`): copied as one word,
// tested as two halves by PointsOffScreen.
typedef union {
    u32 word; /* 0x00 */
    struct {
        s16 x; /* 0x00 */
        s16 y; /* 0x02 */
    } v;
} ScreenXy;

void DrawBox(SVECTOR* a, SVECTOR* b, u32 color);
void DrawWorldBox(s32* min, s32* max, u32 color, s32 value);
LINE_F2* AddLine3D(SVECTOR* pos, u32 color, LINE_F2* line);
void AddLineF4(LINE_F4* line, ScreenXy* xy, u32 color);
s32 PointsOffScreen(ScreenXy* xy, s32 count);
LINE_F2* AddLineF2(LINE_F2* line, ScreenXy* xy, u32 color);

#endif
