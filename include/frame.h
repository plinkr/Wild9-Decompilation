// SPDX-License-Identifier: AGPL-3.0-or-later

// The frame module (src/game/frame.c): the draw buffer swap that starts each
// frame and the iris transition.

#ifndef WILD9_FRAME_H
#define WILD9_FRAME_H

#include "types.h"
#include "decomp.h"

// The iris transition: a textured square of half size `radius` centred on
// the screen and black masks over the rest, one set of primitives per draw
// buffer. While `active`, IrisTransitionTick adds `speed` to `radius` and
// `accel` to `speed` each frame. `unk1` is written 0x2B and never read.
typedef struct {
    u8 active;           /* 0x00 */
    u8 unk1;             /* 0x01 */
    s16 radius;          /* 0x02 */
    s16 speed;           /* 0x04 */
    s16 accel;           /* 0x06 */
    POLY_FT4 window[2];  /* 0x08 */
    POLY_F4 masks[2][4]; /* 0x58 */
} Iris;

// OrderingTablesAlloc allocates each ordering table as 0x1000 bytes.
#define OT_LENGTH 1024

// Counts the frames begun with g_ScriptGlobals.vars.pauseFlags clear.
extern s32 g_LogicFrameCount;
// The buffer being built (0 or 1): it selects g_CurDrawEnv and g_CurOt.
extern s8 g_DrawBufferIndex;
extern FrameEnv* g_CurDrawEnv;
extern u32* g_CurOt;

void FrameBeginSwapOt(void);
s32 StringsDiffer(s8* a, s8* b);
void IrisOpenFromClosed(void);
void IrisOpenStart(void);
void IrisCloseStart(void);
void IrisTransitionTick(void);
void IrisTransitionDraw(void);

#endif
