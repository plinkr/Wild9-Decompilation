// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libpad_padcmd.c
// (MIT, (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Starts the sequence that switches the controller's main mode.
 */
s32 _padSetMainMode(PadInfo* p, u8 offs, u8 lock) {
    if (D_80076448(p) != 0) {
        return 0;
    }
    p->seq = 1;
    p->send_func = func_80066488;
    p->recv_func = func_800664DC;
    p->mode_offs = offs;
    p->mode_lock = lock;
    p->mode_same = offs == p->cur_ex_offs;
    return 1;
}
