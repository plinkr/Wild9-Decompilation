// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_bios_3.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
void func_80062510(void) {
    s32 intr;
    u8 reg;

    reg = *D_800762B4 & 3;
    while (1) {
        intr = func_80060E88();
        if (intr == 0) {
            break;
        }
        if ((intr & 4) && D_80075FF0 != 0) {
            D_80075FF0(D_800762CC[1], D_800786B8);
        }
        if ((intr & 2) && D_80075FEC != 0) {
            D_80075FEC(D_800762CC[0], D_800786B0);
        }
    }
    *D_800762B4 = reg;
}
