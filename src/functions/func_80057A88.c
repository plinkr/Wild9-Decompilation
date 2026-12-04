// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libetc_intr_2.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
IntrEnv* func_80057A88(void) {
    if (D_80074250.interruptsInitialized) {
        return 0;
    }
    *D_800752DC = *D_800752E0 = 0;
    *D_800752E4 = 0x33333333;
    func_80057F90(&D_80074250, sizeof(D_80074250) / sizeof(s32));
    if (setjmp(D_80074250.buf) != 0) {
        func_80057B60();
    }
    D_80074250.buf[1] = (s32)&D_80074250.stack[1004];
    HookEntryInt(D_80074250.buf);
    D_80074250.interruptsInitialized = 1;
    D_800752D8->VSyncCallbacks = startIntrVSync();
    D_800752D8->DMACallback = startIntrDMA();
    _96_remove(D_800752D8);
    ExitCriticalSection();
    return &D_80074250;
}
