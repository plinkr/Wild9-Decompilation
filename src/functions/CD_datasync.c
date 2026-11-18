// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_bios_3.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "psyq/libcd_bios.h"

s32 CD_datasync(s32 mode) {
    s32 ret;

    cd_set_alarm(D_80069AAC);
    while (1) {
        if (cd_get_alarm()) {
            ret = -1;
            break;
        }
        if (!(*D_800762F8 & 0x01000000)) {
            ret = 0;
            break;
        }
        if (mode != 0) {
            ret = 1;
            break;
        }
    }
    return ret;
}
