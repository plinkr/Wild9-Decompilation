// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padseqd.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_800673CC(PadInfo* p) {
    u8 old_id;
    s32 i;

    if ((*p->recv_buf & 0xF0) == 0) {
        p->rx_buf[0] = 0xFF;
        p->rx_buf[1] = 0;
        p->cur_id = 0;
        p->rx_len = 0;
        D_80076430(p);
        return;
    }
    old_id = p->cur_id;
    p->cur_id = *p->recv_buf >> 4;
    if (p->cur_id == 0xF) {
        p->cur_id = old_id;
    } else {
        p->rx_buf[0] = 0;
        p->rx_buf[1] = *p->recv_buf;
        p->rx_len = p->recv_len;
        for (i = 2; i < p->recv_len; i++) {
            p->rx_buf[i] = p->recv_buf[i];
        }
    }
    if ((p->recv_buf[1] == 0 && (p->seq != 1 || p->send_func != 0) &&
         p->unk_50 == 0) ||
        p->cur_id != old_id) {
        D_80076430(p);
    }
    p->retry = 0;
    if (p->seq == 0xFF) {
        return;
    }
    if (p->seq != 0 && p->cmd_queued == 0) {
        return;
    }
    if (p->seq >= 2 && p->seq < 0xFE && *p->recv_buf != 0xF3) {
        D_80076430(p);
        return;
    }
    switch (p->seq) {
    case 0:
        p->state = 1;
        p->seq++;
        break;
    case 1:
        p->index = 0;
        p->seq++;
        break;
    case 0xFE:
        p->seq = 0xFF;
        break;
    default:
        if (p->recv_func != 0) {
            p->seq += p->recv_func(p);
        } else {
            p->seq += _padRecvAtLoadInfo(p);
        }
        break;
    }
}
