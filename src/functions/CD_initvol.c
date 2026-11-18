// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_bios_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 CD_initvol(void) {
    CdlATV vol;

    if (D_800762C8->main_volx.left == 0 && D_800762C8->main_volx.right == 0) {
        D_800762C8->main_vol.left = 0x3FFF;
        D_800762C8->main_vol.right = 0x3FFF;
    }
    D_800762C8->cd_vol.left = 0x3FFF;
    D_800762C8->cd_vol.right = 0x3FFF;
    D_800762C8->spucnt = 0xC001;
    vol.val0 = vol.val2 = 0x80;
    vol.val1 = vol.val3 = 0;
    *D_800762B4 = 2;
    *D_800762BC = vol.val0;
    *D_800762C0 = vol.val1;
    *D_800762B4 = 3;
    *D_800762B8 = vol.val2;
    *D_800762BC = vol.val3;
    *D_800762C0 = 0x20;
    return 0;
}
