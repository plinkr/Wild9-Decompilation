// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
void DrawOTag(u32* p) {
    if (D_80075478.level >= 2) {
        D_80075474(D_80069684, p);
    }
    D_80075470->addque2((s32 (*)(u32, u32))D_80075470->cwc, (u32)p, 0, 0);
}
