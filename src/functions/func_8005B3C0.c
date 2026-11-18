// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
u32 func_8005B3C0(s16 x, s16 y) {
    x = x < 0 ? 0 : (x > D_80075478.w - 1 ? D_80075478.w - 1 : x);
    y = y < 0 ? 0 : (y > D_80075478.h - 1 ? D_80075478.h - 1 : y);
    return 0xE3000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}
