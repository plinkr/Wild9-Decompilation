// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBCD C_009.OBJ.
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libcd_c_009.c
// (MIT, (c) 2026 Bash Alarmist). The data: Ported from psy-q-decomp
// src/cd/c_009.c (MIT, (c) 2024 the psy-q-decomp contributors). Both derive
// from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

// The CD-ROM registers. Nothing here reads these pointers.
static volatile u8* s_C009Hadr0 = (volatile u8*)0x1F801800;
static volatile u8* s_C009Hadr1 = (volatile u8*)0x1F801801;
static volatile u8* s_C009Hadr2 = (volatile u8*)0x1F801802;
static volatile u8* s_C009Hadr3 = (volatile u8*)0x1F801803;

u32 StGetNext(u32** addr, StHEADER** header) {
    volatile StHEADER* ptr = StRingAddr + StRingIdx3;

    if (ptr->id == StREWIND) {
        StRingIdx3 = 0;
        if (StEndFrame) {
            ptr->id = StFREE;
        }
        ptr = StRingAddr + StRingIdx3;
    }
    if (ptr->id == StCOMPLETE) {
        ptr->id = 4;
        *addr = (u32*)(StRingAddr + StRingSize) + StRingIdx3 * 504;
        *header = (StHEADER*)ptr;
        return 0;
    }
    return 1;
}
