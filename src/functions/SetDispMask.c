// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
void SetDispMask(s32 mask) {
    if (D_80075478.level >= 2) {
        D_80075474(D_800695CC, mask);
    }
    if (mask == 0) {
        func_8005CC78((u8*)&D_80075478.disp, -1, sizeof(DISPENV));
    }
    D_80075470->ctl(mask ? 0x03000000 : 0x03000001);
}
