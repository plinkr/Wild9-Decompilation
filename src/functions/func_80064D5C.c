// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padmain.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_80064D5C(void) {
    if ((D_8007648C->mask & 1) == 0 || (D_8007648C->stat & 1) == 0) {
        return 0;
    }
    if (D_80076454 != 0) {
        D_80076454();
    }
    return 1;
}
