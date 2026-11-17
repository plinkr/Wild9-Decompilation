// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libpad_padif.c
// (MIT, (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_80066708(PadInfo* p) {
    s32 ret;

    if (D_800764AC != 0) {
        D_80076444(&p->tap_info[2]);
        D_80076444(&p->tap_info[3]);
    }
    ret = _padSioRW2(p, p->cmd_queued != 0 ? 0 : D_80076478);
    if (ret >= 0) {
        D_800764A4 = (ret & 0xF) * 2;
        if (D_800764A4 == 0) {
            D_800764A4 = 0x20;
        }
        ret = 0;
    }
    return ret;
}
