// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 func_8005BDA8(u32* data, s32 n) {
    s32 i;

    *D_80075580 = 0x04000000;
    for (i = n - 1; i != -1; i--) {
        *D_8007557C = *data++;
    }
    return 0;
}
