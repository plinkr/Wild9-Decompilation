// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libpad_padcmd.c
// (MIT, (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Receive step of the sequence that reads a new controller's counts.
 */
s32 _padRecvAtLoadInfo(PadInfo* p) {
    switch (p->seq) {
    case 2:
        if (p->recv_buf[7] != 0) {
            return 0;
        }
        if (p->id_num == p->recv_buf[3] && p->cur_ex_offs == p->recv_buf[4] &&
            p->act_num == p->recv_buf[5] && p->comb_num == p->recv_buf[6]) {
            p->prev_reply = 0;
        } else {
            p->prev_reply = 0xFFFF;
        }
        p->id_num = p->recv_buf[3];
        p->cur_ex_offs = p->recv_buf[4];
        p->cur_ex_id = 0;
        p->act_num = p->recv_buf[5];
        p->comb_num = p->recv_buf[6];
        p->comb_size = 0;
        if (p->prev_reply != 0) {
            return 0;
        }
        p->unk_eb = 0;
        break;
    case 3:
        if (p->recv_buf[2] != 0 || p->recv_buf[3] != 0) {
            return 0;
        }
        p->cur_ex_id = (p->recv_buf[4] << 8) + p->recv_buf[5];
        if (p->prev_reply != p->cur_ex_id) {
            p->prev_reply = p->cur_ex_id;
            return 0;
        }
        p->prev_reply = 0xFFFF;
        p->unk_eb = 0;
        p->index = 0;
        break;
    case 4:
        if (p->recv_buf[2] != 0 || p->recv_buf[3] != 0) {
            return 0;
        }
        p->comb_size += sizeof(PadCombInfo) + ((p->recv_buf[4] + 3) & ~3);
        p->index++;
        if (p->index < p->comb_num) {
            return 0;
        }
        if (_padGetActSize(p) > 0x80) {
            D_80076430(p);
            p->seq = 0xFE;
            p->state = 2;
        } else {
            if (p->prev_reply != p->comb_size) {
                p->prev_reply = p->comb_size;
                p->index = 0;
                p->comb_size = 0;
                return 0;
            }
            p->prev_reply = 0;
            p->unk_eb = 0;
            p->seq = 0xFF;
            _padLoadActInfo(p, p->info_buf);
            p->seq = 2;
        }
        return 0;
    }
    return 1;
}
