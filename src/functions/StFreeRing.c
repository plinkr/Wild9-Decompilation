// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_c_007.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

u32 StFreeRing(u32* base) {
    s32 n;
    s32 i;
    s16 nSectors;
    StHEADER* hdr;

    // C_007.OBJ declares the ring base (D_80080F3C) as an integer and forms
    // every address from it with integer arithmetic. The store through the
    // resulting short pointer may alias the base, so it is reloaded for each
    // header, as in the ROM.
    n = (base - (u32*)((s32)D_80080F3C + (D_800812B4 << 5))) / 504;
    hdr = (StHEADER*)((s32)D_80080F3C + (n << 5));
    nSectors = hdr->nSectors;
    if ((s16)hdr->id != 4) {
        return 1;
    }
    for (i = 0; i < nSectors; i++) {
        *(s16*)((s32)D_80080F3C + ((i + n) << 5)) = 0;
    }
    D_80080F18 = i + n;
    return 0;
}
