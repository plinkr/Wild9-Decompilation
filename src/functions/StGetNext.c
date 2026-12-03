// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_c_009.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
u32 StGetNext(u32** addr, StHEADER** header) {
    volatile StHEADER* ptr;

    ptr = (volatile StHEADER*)D_80080F3C + D_80080F18;
    if (ptr->id == 1) {
        D_80080F18 = 0;
        if (D_80080F24 != 0) {
            ptr->id = 0;
        }
        ptr = (volatile StHEADER*)D_80080F3C + D_80080F18;
    }
    if (ptr->id == 2) {
        ptr->id = 4;
        *addr = (u32*)((StHEADER*)D_80080F3C + D_800812B4) + D_80080F18 * 0x1F8;
        *header = (StHEADER*)ptr;
        return 0;
    } else {
        return 1;
    }
}
