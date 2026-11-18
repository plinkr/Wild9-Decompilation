// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_c_004_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
void data_ready_callback(void) {
    u16* sp = (u16*)(D_80080F3C + D_80080F04 * 8);

    sp[0] = 2;
    D_8007AAE0 = ((StHEADER*)sp)->loc;
    D_8007AAE4 = ((StHEADER*)sp)->frameCount;
    D_80080F04 = D_80080F00;
    if (D_8007C210 != 0) {
        D_8007C210();
    }
    D_8007D3A0 = 0;
}
