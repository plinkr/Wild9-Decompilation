// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libpad_padcmd.c
// (MIT, (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_80065EAC(PadInfo* p) {
    PadActInfo* act;
    PadCombInfo* comb;
    u8* src;
    s32 sub_sign;
    int n;

    switch (p->seq) {
    case 2:
        if (p->recv_buf[2] != 0 || p->recv_buf[3] != 0) {
            return 0;
        }
        p->id_table[p->index] = (p->recv_buf[4] << 8) + p->recv_buf[5];
        if (p->prev_reply != p->id_table[p->index]) {
            p->prev_reply = p->id_table[p->index];
            return 0;
        }
        p->prev_reply = 0;
        p->unk_eb = 0;
        if (++p->index < p->id_num) {
            return 0;
        }
        p->index = 0;
        break;
    case 3:
        if (p->recv_buf[2] != 0 || p->recv_buf[3] != 0) {
            return 0;
        }
        act = &p->act_table[p->index];
        // The sub byte goes through an int for its sign bit, as in the
        // update below: the ROM reloads it and takes the bit with sra.
        if (act->func == p->recv_buf[4] &&
            act->sub == (p->recv_buf[5] & 0x7F) &&
            act->size == p->recv_buf[6] && act->curr == p->recv_buf[7] &&
            act->sign == (sub_sign = p->recv_buf[5]) >> 7) {
            p->prev_reply = 0;
        } else {
            p->prev_reply = 0xFFFF;
        }
        act->func = p->recv_buf[4];
        act->sub = p->recv_buf[5] & 0x7F;
        act->size = p->recv_buf[6];
        act->curr = p->recv_buf[7];
        sub_sign = p->recv_buf[5];
        act->sign = sub_sign >> 7;
        if (p->prev_reply != 0) {
            return 0;
        }
        p->unk_eb = 0;
        if (++p->index < p->act_num) {
            return 0;
        }
        p->index = 0;
        p->count = 0;
        break;
    case 4:
        if (p->recv_buf[2] != 0) {
            p->count = 0;
            return 0;
        }
        comb = &p->comb_table[p->index];
        if (p->count == 0) {
            p->count = p->recv_buf[4];
            comb->num = p->count;
            src = p->recv_buf + 5;
            n = 3;
            if (p->index == 0) {
                D_8007AB20 = comb->list = (u8*)&p->comb_table[p->comb_num];
            } else {
                D_8007AB20 = comb->list =
                    comb[-1].list + ((comb[-1].num + 3) & ~3);
            }
        } else {
            n = 5;
            src = p->recv_buf + 3;
        }
        while (n-- != 0) {
            if (p->count == 0) {
                break;
            }
            if (D_8007AB20 >= p->info_buf + sizeof(p->info_buf)) {
                p->index = 0;
                p->count = 0;
                return 0;
            }
            if (*D_8007AB20 != *src) {
                p->prev_reply = 0xFFFF;
            }
            *D_8007AB20++ = *src++;
            p->count--;
        }
        if (p->count != 0) {
            return 0;
        }
        if (p->prev_reply != 0) {
            p->prev_reply = 0;
            p->count = 0;
            return 0;
        }
        if (++p->index >= p->comb_num) {
            p->state = 6;
            p->seq = 0xFE;
            p->unk_eb = 0;
            return 0;
        }
        p->count = 0;
        p->unk_eb = 0;
        return 0;
    }
    return 1;
}
