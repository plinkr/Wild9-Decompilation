// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libetc_intr_2.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
IntrHandler func_80057D30(s32 irq, IntrHandler handler) {
    IntrHandler prev;
    s32 mask;

    prev = D_80074250.handlers[irq];
    if (handler != prev && D_80074250.interruptsInitialized) {
        mask = *D_800752E0;
        *D_800752E0 = 0;
        if (handler != 0) {
            D_80074250.handlers[irq] = handler;
            mask |= 1 << irq;
            D_80074250.enabledInterruptsMask |= 1 << irq;
        } else {
            D_80074250.handlers[irq] = 0;
            mask &= ~(1 << irq);
            D_80074250.enabledInterruptsMask &= ~(1 << irq);
        }
        if (irq == 0) {
            ChangeClearPAD(handler == 0);
            ChangeClearRCnt(3, handler == 0);
        }
        if (irq == 4) {
            ChangeClearRCnt(0, handler == 0);
        }
        if (irq == 5) {
            ChangeClearRCnt(1, handler == 0);
        }
        if (irq == 6) {
            ChangeClearRCnt(2, handler == 0);
        }
        *D_800752E0 = mask;
    }
    return prev;
}
