// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_3.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 func_8005C134(void) {
    if (*D_8007558C & 0x01000000) {
        return 1;
    }
    D_800755AC = SetIntrMask(0);
    while (D_800755A0 != D_800755A4 && !(*D_8007558C & 0x01000000)) {
        if (((D_800755A4 + 1) & 0x3F) == D_800755A0 &&
            D_80075478.drawsync == 0) {
            DMACallback(2, 0);
        }
        while (!(*D_80075580 & 0x04000000)) {
        }
        D_8007F700[D_800755A4].func(
            D_8007F700[D_800755A4].p1, D_8007F700[D_800755A4].p2);
        D_800755A4 = (D_800755A4 + 1) & 0x3F;
    }
    SetIntrMask(D_800755AC);
    if (D_800755A0 == D_800755A4 && !(*D_8007558C & 0x01000000) &&
        D_80075478.cb_pending && D_80075478.drawsync) {
        D_80075478.cb_pending = 0;
        D_80075478.drawsync();
    }
    return (D_800755A0 - D_800755A4) & 0x3F;
}
