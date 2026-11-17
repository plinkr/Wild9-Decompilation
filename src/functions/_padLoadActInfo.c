// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libpad_padcmd.c
// (MIT, (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Starts the sequence that loads the controller's tables into `buf`.
 */
s32 _padLoadActInfo(PadInfo* p, u8* buf) {
    u16* id;
    PadActInfo* act;

    if (buf == 0 || p->act_table != 0 || D_80076448(p) != 0) {
        return 0;
    }
    p->state = 4;
    id = (u16*)((((s32)buf + 3) >> 2) << 2);
    p->id_table = id;
    p->seq = 1;
    p->send_func = func_80065E04;
    p->recv_func = func_80065EAC;
    p->index = 0;
    act = (PadActInfo*)((u32*)id + ((p->id_num + 1) >> 1));
    p->act_table = act;
    p->comb_table =
        (PadCombInfo*)((u32*)act +
                       ((p->act_num * sizeof(PadActInfo) + 3) >> 2));
    return 1;
}
