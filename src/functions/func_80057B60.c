// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libetc_intr_2.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
void func_80057B60(void) {
    s32 i;
    u16 mask;

    if (!D_80074250.interruptsInitialized) {
        printf(D_8006918C, *D_800752DC);
        ReturnFromException();
    }
    D_80074250.inInterrupt = 1;
    while ((mask = (D_80074250.enabledInterruptsMask & *D_800752DC) &
                   *D_800752E0) != 0) {
        for (i = 0; mask && i < 11; ++i, mask >>= 1) {
            if (mask & 1) {
                *D_800752DC = ~(1 << i);
                if (D_80074250.handlers[i] != 0) {
                    D_80074250.handlers[i]();
                }
            }
        }
    }
    if (*D_800752DC & *D_800752E0) {
        if (D_800752E8++ > 0x800) {
            printf(D_800691A8, *D_800752DC, *D_800752E0);
            D_800752E8 = 0;
            *D_800752DC = 0;
        }
    } else {
        D_800752E8 = 0;
    }
    D_80074250.inInterrupt = 0;
    ReturnFromException();
}
