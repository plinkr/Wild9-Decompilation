// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padseqd.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Handles a failed transfer on a direct port; gives up after 12 in a row.
 */
void _dirFailAuto(PadInfo* p, s32 result) {
    p->fail_count++;
    switch (p->seq) {
    case 0:
        break;
    case 1:
        if (p->retry < 11) {
            p->retry++;
        } else {
            p->state = 2;
            p->seq = 0xFF;
        }
        return;
    default:
        if (p->retry < 11) {
            p->retry++;
            return;
        }
        if (p->state != 0) {
            D_80076430(p);
        }
        break;
    }
    if (*p->recv_buf != 0xF3) {
        p->rx_buf[0] = 0xFF;
        p->rx_buf[1] = 0;
        p->cur_id = 0;
        p->rx_len = 0;
    }
}
