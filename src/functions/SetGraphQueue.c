// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 SetGraphQueue(s32 mode) {
    u8 prev = D_80075478.queue;

    if (D_80075478.level >= 2) {
        D_80075474(D_8006959C, mode);
    }
    if (mode != D_80075478.queue) {
        D_80075470->reset(1);
        D_80075478.queue = mode;
        DMACallback(2, 0);
    }
    return prev;
}
