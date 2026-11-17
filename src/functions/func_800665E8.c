// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libpad_padif.c
// (MIT, (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_800665E8(PadInfo* p) {
    D_800764AC = D_80076444(p);
    p->recv_buf[0] = 0;
    return _padSioRW(p, -2);
}
