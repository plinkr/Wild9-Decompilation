// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libpad_padcmd.c
// (MIT, (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_800664DC(PadInfo* p) {
    if (p->mode_same != 0) {
        if (p->seq == 2) {
            return 1;
        }
        p->seq = 0xFE;
    } else {
        D_80076430(p);
    }
    return 0;
}
