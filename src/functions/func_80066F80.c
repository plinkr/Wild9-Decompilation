// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padportd.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_80066F80(PadInfo* p) {
    s32 i;
    s32 j;
    s32 found;
    s32 n;
    s32 mask;
    u8* align;
    u8* bp;

    bzero(p->act_enable, 6);
    if (p->cur_ex_id != 0 && p->act_data != 0) {
        n = (p->act_len < 7) ? p->act_len : 6;
        for (i = 0; i < p->act_num; i++) {
            found = 0;
            mask = (p->act_table[i].size != 0) ? 0xFF : 1;
            align = p->act_align;
            bp = p->act_data;
            for (j = 0; j < n; j++) {
                if (*align == i && (*bp & mask)) {
                    found = 1;
                    break;
                }
                align++;
                bp++;
            }
            if (found) {
                if (D_80076474 + p->act_table[i].curr < 61) {
                    D_80076474 += p->act_table[i].curr;
                } else {
                    found = 0;
                }
            }
            if (found) {
                align = p->act_align;
                bp = p->act_enable;
                for (j = 0; j < n; j++) {
                    if (*align++ == i) {
                        *bp = 1;
                    }
                    bp++;
                }
            }
        }
    } else if ((p->cur_id == 4 || p->cur_id == 5 || p->cur_id == 7) &&
               p->cur_ex_id == 0 && p->act_len >= 2) {
        if ((p->act_data[0] & 0xC0) == 0x40 && (p->act_data[1] & 1) &&
            D_80076474 + 10 < 61) {
            p->act_enable[0] = p->act_enable[1] = 1;
            D_80076474 += 10;
        }
    } else if (p->cur_id == 3) {
        p->act_enable[0] = 1;
    } else if (p->cur_ex_id == 0) {
        for (j = 0; j < 6; j++) {
            p->act_enable[j] = 1;
        }
    }
}
