// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_bios_2.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 CD_init(void) {
    puts(D_80069A94);
    printf(D_80069AA0, D_800762D0);
    D_8007600D = 0;
    D_8007600C = 0;
    D_80075FF0 = 0;
    D_80075FEC = 0;
    D_80076000 = 0;
    // BIOS.OBJ declares this byte as a word.
    *(s32*)&D_80075FFC = 0;
    ResetCallback();
    InterruptCallback(2, func_80062510);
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
    CD_cw(1, 0, 0, 0);
    if (*(s32*)&D_80075FFC & 0x10) {
        CD_cw(1, 0, 0, 0);
    }
    if (CD_cw(0xA, 0, 0, 0)) {
        return -1;
    }
    if (CD_cw(0xC, 0, 0, 0)) {
        return -1;
    }
    if (CD_sync(0, 0) != 2) {
        return -1;
    }
    return 0;
}
