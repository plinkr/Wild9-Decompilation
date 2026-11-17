// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libpad_padif.c
// (MIT, (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_80066630(PadInfo* p) {
    if (D_8007646C == D_8007647C && D_80076468 != 0) {
        D_8007645C();
        D_80076458();
    }
    if (D_800764AC != 0) {
        D_80076444(&p->tap_info[0]);
        D_80076444(&p->tap_info[1]);
    }
    if (p->cmd_queued != 0) {
        return _padSioRW2(p, p->cmd_queued);
    }
    return _padSioRW2(p, 0x42);
}
