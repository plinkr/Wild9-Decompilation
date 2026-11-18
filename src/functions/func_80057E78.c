// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libetc_intr_2.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "functions.h"
#include "globals.h"
IntrEnv* func_80057E78(void) {
    if (!D_80074250.interruptsInitialized) {
        return 0;
    }
    EnterCriticalSection();
    D_80074250.savedMask = *D_800752E0;
    D_80074250.savedPcr = *D_800752E4;
    *D_800752DC = *D_800752E0 = 0;
    *D_800752E4 &= 0x77777777;
    ResetEntryInt();
    D_80074250.interruptsInitialized = 0;
    return &D_80074250;
}
