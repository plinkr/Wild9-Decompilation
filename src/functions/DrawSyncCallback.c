// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
u32 DrawSyncCallback(void (*func)(void)) {
    void (*prev)(void);

    if (D_80075478.level >= 2) {
        D_80075474(D_800695B0, func);
    }
    prev = D_80075478.drawsync;
    D_80075478.drawsync = func;
    return (u32)prev;
}
