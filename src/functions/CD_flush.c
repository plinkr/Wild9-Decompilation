// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_bios_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "functions.h"
#include "globals.h"
void CD_flush(void) {
    *D_800762B4 = 1;
    while (*D_800762C0 & 7) {
        *D_800762B4 = 1;
        *D_800762C0 = 7;
        *D_800762BC = 7;
    }
    D_800762CC[1] = D_800762CC[2] = 0;
    D_800762CC[0] = 2;
    *D_800762B4 = 0;
    *D_800762C0 = 0;
    *D_800762C4 = 0x1325;
}
