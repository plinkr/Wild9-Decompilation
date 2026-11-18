// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libetc_intr_dma_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
void* startIntrDMA(void) {
    func_8005839C((s32*)D_8007532C, 8);
    *D_80075328 = 0;
    InterruptCallback(3, func_80058170);
    return func_800582F0;
}
