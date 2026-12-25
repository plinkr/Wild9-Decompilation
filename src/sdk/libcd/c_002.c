// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBCD C_002.OBJ.
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libcd_c_002.c
// (MIT, (c) 2026 Bash Alarmist). The data: Ported from psy-q-decomp
// src/cd/c_002.c (MIT, (c) 2024 the psy-q-decomp contributors). Both derive
// from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

// The CD-ROM registers. Nothing here reads these pointers.
static volatile u8* s_C002Hadr0 = (volatile u8*)0x1F801800;
static volatile u8* s_C002Hadr1 = (volatile u8*)0x1F801801;
static volatile u8* s_C002Hadr2 = (volatile u8*)0x1F801802;
static volatile u8* s_C002Hadr3 = (volatile u8*)0x1F801803;

void StClearRing(void) {
    StRingIdx3 = 0;
    StRingIdx2 = 0;
    StRingIdx1 = 0;
    StFinalSector = 0;
    init_ring_status(0, StRingSize);
    StCdIntrFlag = 0;
    Stsector_offset = 0;
    Stframe_no = 0;
}
