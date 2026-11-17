// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padportd.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

void func_80066D58(PadInfo* p) {
    u8* align;
    s32 i;

    if (p->state != 0) {
        p->state = 0;
        p->seq = 0;
        p->cur_ex_id = 0;
        p->send_func = 0;
        p->recv_func = 0;
        p->id_num = 0;
        p->cur_ex_offs = 0;
        // The original clears cur_ex_id twice.
        p->cur_ex_id = 0;
        p->act_num = 0;
        p->comb_num = 0;
        p->id_table = 0;
        p->act_table = 0;
        p->comb_table = 0;
        align = p->act_align;
        for (i = 0; i < 6; i++) {
            *align++ = 0xFF;
        }
    }
}
