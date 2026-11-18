// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 SetGraphDebug(s32 level) {
    u8 prev = D_80075478.level;

    D_80075478.level = level;
    if (D_80075478.level) {
        D_80075474(
            D_80069570, D_80075478.level, D_80075478.type, D_80075478.reverse);
    }
    return prev;
}
