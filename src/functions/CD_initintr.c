// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_bios_2.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
void CD_initintr(void) {
    D_80075FF0 = 0;
    D_80075FEC = 0;
    D_80076000 = 0;
    // BIOS.OBJ declares this byte as a word, so it is cleared with sw.
    *(s32*)&D_80075FFC = 0;
    ResetCallback();
    InterruptCallback(2, func_80062510);
}
