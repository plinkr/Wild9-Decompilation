// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBCD C_005.OBJ.
// Ported from psy-q-decomp src/cd/c_005.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

// The CD-ROM registers. Nothing here reads these pointers.
static volatile u8* s_C005Hadr0 = (volatile u8*)0x1F801800;
static volatile u8* s_C005Hadr1 = (volatile u8*)0x1F801801;
static volatile u8* s_C005Hadr2 = (volatile u8*)0x1F801802;
static volatile u8* s_C005Hadr3 = (volatile u8*)0x1F801803;

// Called when a frame is complete; and at the end frame, or when a frame does
// not fit in the ring and there is no end frame. Not static: the PsyQ
// signatures list them as external symbols.
void (*StFunc1)();
void (*StFunc2)();

void StSetStream(
    s32 mode, s32 startFrame, s32 endFrame, void (*func1)(), void (*func2)()) {
    StSetMask(1, startFrame, endFrame);
    StEmu_Addr = NULL;
    StFunc1 = func1;
    StRgb24 = mode & 1;
    CChannel = 0;
    StCHANNEL = 0;
    Stsector_offset = 0;
    Stframe_no = 0;
    StFunc2 = func2;
}
