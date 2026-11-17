// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_waitrc2.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Starts a wait of `wait` ticks of the system clock / 8, timed on root
 * counter 2.
 */
void setRC2wait(u32 wait) {
    D_8007F6FC = wait;
    D_8007B198 = RCNT2_COUNT;
}
