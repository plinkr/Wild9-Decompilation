// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_waitrc2.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Returns 1 once the root counter 2 wait started by setRC2wait is over.
 */
s32 chkRC2wait(void) {
    u32 now = RCNT2_COUNT;

    if (now < D_8007B198) {
        if (RCNT2_TARGET != 0) {
            now += RCNT2_TARGET;
        } else {
            now += 0x10000;
        }
    }
    if (RCNT2_MODE & RCNT2_MODE_CLOCK_DIV8) {
        return now - D_8007B198 >= D_8007F6FC;
    }
    return (now - D_8007B198) / 8 >= D_8007F6FC;
}
