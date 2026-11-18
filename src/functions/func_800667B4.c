// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libpad_padif.c
// (MIT, (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Step 3 of a controller transfer: sends the next byte and checks that the
 * controller answered 0x5A. Returns the byte, a negative error, or -4.
 */
s32 func_800667B4(PadInfo* p) {
    s32 mtap;
    s32 ret;

    mtap = 0;
    if ((p->recv_buf[0] >> 4) == 8) {
        mtap = p->cmd_queued == 0;
    }
    ret = _padSioRW2(p, D_80076434(p, mtap));
    if (ret == 0x5A || ret == 0 || ret < 0) {
        return ret;
    }
    return -4;
}
