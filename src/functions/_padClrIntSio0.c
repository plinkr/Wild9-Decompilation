// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padmain.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Acknowledges the controller port interrupt.
 */
s32 _padClrIntSio0(void) {
    D_8007648C->stat = ~0x80;
    while (D_80076490->stat & 0x80) {
        if (chkRC2wait()) {
            return 0;
        }
    }
    D_80076490->ctrl |= 0x10;
    return 1;
}
