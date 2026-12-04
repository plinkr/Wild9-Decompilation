// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_bios_3.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 CD_getsector2(void* madr, s32 size) {
    volatile s32 chcr;

    *D_800762B4 = 0;
    *D_800762C0 = 0x80;
    *D_800762E8 = 0x21020843;
    *D_800762C4 = 0x1325;
    *D_800762EC |= 0x8000;
    *D_800762F0 = (u32)madr;
    *D_800762F4 = (u32)size | 0x10000;

    while ((*D_800762B4 & 0x40) == 0)
        ;

    *D_800762F8 = 0x11400100;
    chcr = *D_800762F8;
    return 0;
}
