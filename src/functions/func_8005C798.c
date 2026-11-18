// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_4.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 func_8005C798(s32 mode) {
    *D_80075580 = 0x10000007;
    if ((*D_8007557C & 0xFFFFFF) != 2) {
        *D_8007557C = 0xE1001000 | (*D_80075580 & 0x3FFF);
        *D_8007557C;
        return 0;
    } else if (!(mode & 8)) {
        return 1;
    } else {
        *D_80075580 = 0x09000001;
        return 2;
    }
}
