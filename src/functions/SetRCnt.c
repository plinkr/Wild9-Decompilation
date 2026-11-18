// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libapi_counter_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 SetRCnt(s32 spec, u16 target, s32 flags) {
    s32 n = spec & 0xFFFF;
    s32 mode = 0x48;

    if (n > 2) {
        return 0;
    }
    D_800741BC[n].mode = 0;
    D_800741BC[n].target = target;
    if ((u32)n < 2) {
        if (flags & RCntMdGATE) {
            mode = 0x49;
        }
        if ((flags & RCntMdSC) == 0) {
            mode |= 0x100;
        }
    } else if (n == 2) {
        if ((flags & RCntMdSC) == 0) {
            mode = 0x248;
        }
    }
    if (flags & RCntMdINTR) {
        mode |= 0x10;
    }
    D_800741BC[n].mode = mode;
    return 1;
}
