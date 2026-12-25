// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBCD C_010.OBJ.
// Ported from psy-q-decomp src/cd/c_010.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

// The CD-ROM registers. Nothing here reads these pointers.
static volatile u8* s_C010Hadr0 = (volatile u8*)0x1F801800;
static volatile u8* s_C010Hadr1 = (volatile u8*)0x1F801801;
static volatile u8* s_C010Hadr2 = (volatile u8*)0x1F801802;
static volatile u8* s_C010Hadr3 = (volatile u8*)0x1F801803;

void StSetMask(s32 mask, s32 startFrame, s32 endFrame) {
    StSTART_FLAG = mask;
    StStartFrame = startFrame;
    StEndFrame = endFrame;
}
