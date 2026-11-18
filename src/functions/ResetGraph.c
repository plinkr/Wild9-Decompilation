// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 ResetGraph(s32 mode) {
    switch (mode & 7) {
    case 0:
    case 3:
        printf(D_8006953C, &D_80075430, &D_80075478);
    case 5:
        func_8005CC78((u8*)&D_80075478, 0, sizeof(GpuEnv));
        ResetCallback();
        GPU_cw((u32)D_80075470 & 0xFFFFFF);
        D_80075478.type = func_8005C394(mode);
        D_80075478.queue = 1;
        D_80075478.w = D_800754F8[D_80075478.type];
        D_80075478.h = D_80075504[D_80075478.type];
        func_8005CC78((u8*)&D_80075478.draw, -1, sizeof(DRAWENV));
        func_8005CC78((u8*)&D_80075478.disp, -1, sizeof(DISPENV));
        return D_80075478.type;
    }
    if (D_80075478.level >= 2) {
        D_80075474(D_8006955C, mode);
    }
    return D_80075470->reset(1);
}
