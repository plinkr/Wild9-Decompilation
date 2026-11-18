// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_5.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "psyq/libgpu_sys.h"

s32 DrawOTag2(u32* p) {
    if (D_80075478.level >= 2) {
        D_80075474(D_80069684, p);
    }
    gpu_set_alarm();
    while ((*D_8007558C & 0x01000000) || !(*D_80075580 & 0x04000000)) {
        if (func_8005C654()) {
            return -1;
        }
    }
    DMACallback(2, func_8005CC50);
    D_80075470->cwc(p);
    return 0;
}
