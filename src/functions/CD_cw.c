// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_bios_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "psyq/libcd_bios.h"

s32 CD_cw(u8 com, u8* param, u8* result, s32 arg3) {
    s32 i;

    if (D_80075FF8 > 1) {
        printf(D_80069A40, D_80076014[com]);
    }
    if (D_800760B4[3][com] != 0 && param == 0) {
        if (D_80075FF8 > 0) {
            printf(D_80069A48, D_80076014[com]);
        }
        return -2;
    }
    CD_sync(0, 0);
    if (com == 2) {
        for (i = 0; i < 4; i++) {
            D_80076008[i] = param[i];
        }
    }
    if (com == 0xE) {
        D_8007600C = *param;
    }
    D_800762CC[0] = 0;
    if (D_800760B4[1][com]) {
        D_800762CC[1] = 0;
    }
    *D_800762B4 = 0;
    for (i = 0; i < D_800760B4[3][com]; i++) {
        *D_800762BC = param[i];
    }
    D_8007600D = com;
    *D_800762B8 = com;
    if (arg3 != 0) {
        return 0;
    }
    cd_set_alarm(D_80069A58);
    while (D_800762CC[0] == 0) {
        if (cd_get_alarm()) {
            return -1;
        }
        if (CheckCallback()) {
            cd_callback();
        }
    }
    cd_memcpy(result, D_800786B0, 8);
    return -(D_800762CC[0] == 5);
}
