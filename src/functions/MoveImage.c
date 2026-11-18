// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 MoveImage(RECT* rect, s32 x, s32 y) {
    func_8005A078(D_80069648, rect);
    if (rect->w == 0 || rect->h == 0) {
        return -1;
    }
    D_80075510[2] = *(u32*)&rect->x;
    D_80075510[3] = (y << 16) | (x & 0xFFFF);
    D_80075510[4] = *(u32*)&rect->w;
    return D_80075470->addque2((s32 (*)(u32, u32))D_80075470->cwc,
                               (u32)D_80075510, sizeof(D_80075510), 0);
}
