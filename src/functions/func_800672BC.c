// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padseqd.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_800672BC(PadInfo* p) {
    if (*p->recv_buf == 0xF3) {
        if (p->cur_id == 0) {
            _padCmdParaMode(p, 0);
            return 0;
        }
        if (p->seq == 0xFF) {
            _padCmdParaMode(p, 0);
            return 0;
        }
        if (p->state == 2) {
            D_80076430(p);
        }
    }
    switch (p->seq) {
    case 0:
        break;
    case 1:
        _padCmdParaMode(p, 1);
        break;
    case 0xFE:
        _padCmdParaMode(p, 0);
        break;
    case 0xFF:
        break;
    default:
        if (p->send_func != 0) {
            p->send_func(p);
        } else {
            _padSendAtLoadInfo(p);
        }
        break;
    }
    return 0;
}
