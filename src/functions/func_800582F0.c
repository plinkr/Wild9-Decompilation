// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libetc_intr_dma_2.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
Callback func_800582F0(s32 index, Callback callback) {
    Callback prev = D_8007532C[index];

    if (callback != prev) {
        if (callback != 0) {
            D_8007532C[index] = callback;
            *D_80075328 =
                (*D_80075328 & 0xFFFFFF) | 0x800000 | (1 << (index + 16));
        } else {
            D_8007532C[index] = 0;
            *D_80075328 =
                ((*D_80075328 & 0xFFFFFF) | 0x800000) & ~(1 << (index + 16));
        }
    }
    return prev;
}
