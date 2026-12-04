// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_bios_3.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 CD_getsector(void* a0, s32 a1) {
    *D_800762B4 = 0;
    *D_800762C0 = 0x80;
    *D_800762E8 = 0x20943;
    *D_800762C4 = 0x1323;
    *D_800762EC |= 0x8000;
    *D_800762F0 = (u32)a0;
    *D_800762F4 = (u32)a1 | 0x10000;

    while ((*D_800762B4 & 0x40) == 0)
        ;

    *D_800762F8 = 0x11000000;
    while ((*D_800762F8 & 0x1000000) != 0)
        ;

    *D_800762C4 = 0x1325;
    return 0;
}
