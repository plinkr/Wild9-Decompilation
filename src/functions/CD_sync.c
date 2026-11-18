// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_bios_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "psyq/libcd_bios.h"

s32 CD_sync(s32 mode, u8* result) {
    s32 sync;

    cd_set_alarm(D_80069A2C);
    while (1) {
        if (cd_get_alarm()) {
            return -1;
        }
        if (CheckCallback()) {
            cd_callback();
        }
        sync = D_800762CC[0];
        if (sync == 2 || sync == 5) {
            D_800762CC[0] = 2;
            cd_memcpy(result, D_800786B0, 8);
            return sync;
        }
        if (mode != 0) {
            return 0;
        }
    }
}
