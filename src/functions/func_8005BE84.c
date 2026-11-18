// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_3.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 func_8005BE84(s32 (*func)(u32 p1, u32 p2), u32 p1, s32 len, u32 p2) {
    s32 i;

    func_8005C620();
    while (((D_800755A0 + 1) & 0x3F) == D_800755A4) {
        if (func_8005C654()) {
            return -1;
        }
        func_8005C134();
    }
    D_800755A8 = SetIntrMask(0);
    D_80075478.cb_pending = 1;
    if (D_80075478.queue == 0 ||
        (D_800755A0 == D_800755A4 && !(*D_8007558C & 0x01000000) &&
         D_80075478.drawsync == 0)) {
        while (!(*D_80075580 & 0x04000000)) {
        }
        func(p1, p2);
        SetIntrMask(D_800755A8);
        return 0;
    }
    DMACallback(2, (Callback)func_8005C134);
    if (len) {
        for (i = 0; i < len / 4; i++) {
            D_8007F700[D_800755A0].buf[i] = ((u32*)p1)[i];
        }
        D_8007F700[D_800755A0].p1 = (u32)D_8007F700[D_800755A0].buf;
    } else {
        D_8007F700[D_800755A0].p1 = p1;
    }
    D_8007F700[D_800755A0].p2 = p2;
    D_8007F700[D_800755A0].func = func;
    D_800755A0 = (D_800755A0 + 1) & 0x3F;
    SetIntrMask(D_800755A8);
    func_8005C134();
    return (D_800755A0 - D_800755A4) & 0x3F;
}
