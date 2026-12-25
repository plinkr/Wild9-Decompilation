// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBCD C_004.OBJ.
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libcd_c_004_1.c
// (MIT, (c) 2026 Bash Alarmist). StGetBackloc and the data: Ported from
// psy-q-decomp src/cd/c_004.c (MIT, (c) 2024 the psy-q-decomp contributors).
// Both derive from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

// The CD-ROM registers. Nothing here reads these pointers.
static volatile u8* s_C004Hadr0 = (volatile u8*)0x1F801800;
static volatile u8* s_C004Hadr1 = (volatile u8*)0x1F801801;
static volatile u8* s_C004Hadr2 = (volatile u8*)0x1F801802;
static volatile u8* s_C004Hadr3 = (volatile u8*)0x1F801803;

// Where the last complete frame starts on the disc, and its number.
static CdlLOC s_StLastFrameLoc;
static s32 s_StLastFrameNo;

void data_ready_callback(void) {
    StHEADER* header = StRingAddr + StRingIdx2;
    u16* id = &header->id; // header->id = StCOMPLETE is scheduled elsewhere

    *id = StCOMPLETE;
    s_StLastFrameLoc = header->loc;
    s_StLastFrameNo = header->frameCount;
    StRingIdx2 = StRingIdx1;
    if (StFunc1) {
        StFunc1();
    }
    StFinalSector = 0;
}

s32 StGetBackloc(CdlLOC* loc) {
    if (StMode) {
        return -1;
    }
    CdIntToPos(CdPosToInt(&s_StLastFrameLoc) + 1, loc);
    return s_StLastFrameNo;
}
