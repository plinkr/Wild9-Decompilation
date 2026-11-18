// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libetc_intr_2.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "functions.h"
#include "globals.h"
IntrEnv* func_80057F18(void) {
    if (D_80074250.interruptsInitialized) {
        return 0;
    }
    HookEntryInt(D_80074250.buf);
    D_80074250.interruptsInitialized = 1;
    *D_800752E0 = D_80074250.savedMask;
    *D_800752E4 = D_80074250.savedPcr;
    ExitCriticalSection();
    return &D_80074250;
}
