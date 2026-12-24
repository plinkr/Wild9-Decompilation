// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_c_002.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "functions.h"
#include "globals.h"
void StClearRing(void) {
    D_80080F18 = 0;
    D_80080F04 = 0;
    D_80080F00 = 0;
    D_8007D3A0 = 0;
    init_ring_status(0, D_800812B4);
    StCdIntrFlag = 0;
    D_8007B2E0 = 0;
    D_8007AFA0 = 0;
}
