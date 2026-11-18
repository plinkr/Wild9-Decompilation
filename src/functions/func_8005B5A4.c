// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 func_8005B5A4(u32* ot, s32 n) {
    *D_8007559C |= 0x08000000;
    *D_80075598 = 0;
    *D_80075590 = ot - 1 + n;
    *D_80075594 = n;
    *D_80075598 = 0x11000002;
    func_8005C620();
    while (*D_80075598 & 0x01000000) {
        if (func_8005C654()) {
            return -1;
        }
    }
    return n;
}
