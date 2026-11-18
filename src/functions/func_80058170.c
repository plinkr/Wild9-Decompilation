// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libetc_intr_dma_2.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
void func_80058170(void) {
    u32 mask;
    s32 i;

    while ((mask = (*D_80075328 >> 24) & 0x7f) != 0) {
        for (i = 0; mask != 0 && i < 7; i++, mask >>= 1) {
            if (mask & 1) {
                *D_80075328 &= (0xffffff | (1 << (i + 24)));
                if (D_8007532C[i] != 0) {
                    D_8007532C[i]();
                }
            }
        }
    }

    if ((*D_80075328 & 0xFF000000) == 0x80000000 || *D_80075328 & 0x8000) {
        printf(D_800691C8, *D_80075328);
        for (i = 0; i < 7; i++) {
            printf(D_800691E4, i, D_8007534C[4 * i]);
        }
    }
}
