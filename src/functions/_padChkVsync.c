// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padmain.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Returns and clears the flag the interrupt handler sets at each vertical
 * blank.
 */
s32 _padChkVsync(void) {
    s32 ret = D_80076494;

    D_80076494 = 0;
    return ret;
}
