// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBCD C_007.OBJ.
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libcd_c_007.c
// (MIT, (c) 2026 Bash Alarmist). The data: Ported from psy-q-decomp
// src/cd/c_007.c (MIT, (c) 2024 the psy-q-decomp contributors). Both derive
// from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

// This object takes the ring as an integer, where the others have a pointer: as
// headers, StFreeRing does not match.
extern s32 StRingAddr;
extern volatile s32 StRingSize;
extern s32 StRingIdx3;

// The CD-ROM registers. Nothing here reads these pointers.
static volatile u8* s_C007Hadr0 = (volatile u8*)0x1F801800;
static volatile u8* s_C007Hadr1 = (volatile u8*)0x1F801801;
static volatile u8* s_C007Hadr2 = (volatile u8*)0x1F801802;
static volatile u8* s_C007Hadr3 = (volatile u8*)0x1F801803;

u32 StFreeRing(u32* base) {
    s32 n;
    s32 i;
    s16 nSectors;
    StHEADER* hdr;

    n = (base - (u32*)(StRingAddr + (StRingSize << 5))) / 504;
    hdr = (StHEADER*)(StRingAddr + (n << 5));
    nSectors = hdr->nSectors;
    if ((s16)hdr->id != 4) {
        return 1;
    }
    // The s16 store may alias StRingAddr, so it is loaded again for each
    // header.
    for (i = 0; i < nSectors; i++) {
        *(s16*)(StRingAddr + ((i + n) << 5)) = 0;
    }
    StRingIdx3 = i + n;
    return 0;
}
