// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 ClearImage(RECT* rect, u8 r, u8 g, u8 b) {
    func_8005A078(D_80069618, rect);
    return D_80075470->addque2((s32 (*)(u32, u32))D_80075470->clr, (u32)rect,
                               sizeof(RECT), (b << 16) | (g << 8) | r);
}
