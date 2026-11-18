// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_cdread2_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 CdRead2(s32 mode) {
    u8 param;

    param = mode;
    CdControl(0xE, &param, 0);
    if (mode & 0x100) {
        if (mode & 0x20) {
            D_8007B2E8 = 0;
        } else {
            D_8007B2E8 = 1;
        }
        CdDataCallback((Callback)data_ready_callback);
        CdReadyCallback((CdlCB)func_8006380C);
    }
    return CdControl(0x1B, 0, 0);
}
