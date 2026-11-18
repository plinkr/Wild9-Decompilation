// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_5.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "psyq/libgpu_sys.h"

s32 MoveImage2(RECT* rect, s32 x, s32 y) {
    func_8005A078(D_80069648, rect);
    gpu_set_alarm();
    while ((*D_8007558C & 0x01000000) || !(*D_80075580 & 0x04000000)) {
        if (func_8005C654()) {
            return -1;
        }
    }
    DMACallback(2, func_8005CC50);
    if (rect->w == 0 || rect->h == 0) {
        return -1;
    }
    D_80075510[2] = *(u32*)&rect->x;
    D_80075510[3] = (y << 16) | (x & 0xFFFF);
    D_80075510[4] = *(u32*)&rect->w;
    D_80075470->cwc(D_80075510);
    return 0;
}
