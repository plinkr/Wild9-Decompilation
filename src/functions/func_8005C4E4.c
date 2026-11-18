// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_3.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 func_8005C4E4(s32 mode) {
    s32 queued;

    if (mode == 0) {
        func_8005C620();
        while (D_800755A0 != D_800755A4) {
            func_8005C134();
            if (func_8005C654()) {
                return -1;
            }
        }
        while ((*D_8007558C & 0x01000000) || !(*D_80075580 & 0x04000000)) {
            if (func_8005C654()) {
                return -1;
            }
        }
        return 0;
    }
    queued = (D_800755A0 - D_800755A4) & 0x3F;
    if (queued) {
        func_8005C134();
    }
    if ((*D_8007558C & 0x01000000) || !(*D_80075580 & 0x04000000)) {
        if (queued) {
            return queued;
        }
        return 1;
    }
    return queued;
}
