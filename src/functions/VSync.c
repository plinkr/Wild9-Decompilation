// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libetc_vsync_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 VSync(s32 mode) {
    volatile s32 h;
    s32 stat;
    s32 ret;
    s32 v;
    s32 timeout;
    s32 n;

    stat = *D_800741E0;
    do {
        h = *D_800741E4;
    } while (h != *D_800741E4);
    ret = (h - D_800741E8) & 0xFFFF;
    if (mode < 0) {
        return D_80075318;
    }
    if (mode == 1) {
        return ret;
    }
    n = 1;
    v = mode > 0 ? D_800741EC - n + mode : D_800741EC;
    timeout = mode > 0 ? mode - n : 0;
    func_8005783C(v, timeout);
    stat = *D_800741E0;
    func_8005783C(D_80075318 + 1, 1);
    if (stat & 0x400000 && (stat ^ *D_800741E0) >= 0) {
        do {
        } while (!((stat ^ *D_800741E0) & 0x80000000));
    }
    D_800741EC = D_80075318;
    do {
        D_800741E8 = *D_800741E4;
    } while (D_800741E8 != *D_800741E4);
    return ret;
}
