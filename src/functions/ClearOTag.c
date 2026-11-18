// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
u32* ClearOTag(u32* ot, s32 n) {
    if (D_80075478.level >= 2) {
        D_80075474(D_80069654, ot, n);
    }
    while (--n) {
        ((P_TAG*)ot)->len = 0;
        ((P_TAG*)ot)->addr = (u32)(ot + 1);
        ot++;
    }
    D_80075538[0] = ((u32)D_80075524 & 0xFFFFFF) | 0x04000000;
    *ot = (u32)D_80075538 & 0xFFFFFF;
    return ot;
}
