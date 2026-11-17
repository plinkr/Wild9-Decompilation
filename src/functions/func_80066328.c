// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libpad_padcmd.c
// (MIT, (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

s32 func_80066328(PadInfo* p) {
    s32 i;
    s32 j;
    s32 n;
    s32 size;
    u8* a;

    for (i = 0; i < p->act_num; i++) {
        a = p->align_data;
        n = 0;
        for (j = 0; j < 6; j++) {
            if (*a++ == i) {
                n++;
            }
        }
        size = p->act_table[i].size;
        a = p->align_data;
        if (size == 0) {
            size = 1;
        }
        for (j = 0; j < 6; j++) {
            if (*a++ == i) {
                if (n < size) {
                    p->act_align[j] = 0xFF;
                    n--;
                } else {
                    p->act_align[j] = i;
                }
            }
        }
    }
    p->seq = 0xFE;
    return 0;
}
