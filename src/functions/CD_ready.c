// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_bios_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "psyq/libcd_bios.h"

s32 CD_ready(s32 mode, u8* result) {
    s32 c;
    s32 ready;

    cd_set_alarm(D_80069A34);
    while (1) {
        if (cd_get_alarm()) {
            return -1;
        }
        if (CheckCallback()) {
            cd_callback();
        }
        c = D_800762CC[2];
        if (c != 0) {
            D_800762CC[2] = 0;
            cd_memcpy(result, D_800786C0, 8);
            return c;
        }
        ready = D_800762CC[1];
        if (ready != 0) {
            D_800762CC[1] = 0;
            cd_memcpy(result, D_800786B8, 8);
            return ready;
        }
        if (mode != 0) {
            return 0;
        }
    }
}
