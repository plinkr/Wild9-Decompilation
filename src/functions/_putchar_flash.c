// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libc2_putchar.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "functions.h"
#include "globals.h"
void _putchar_flash(void) {
    if (D_800753EC > 0) {
        write(1, D_800784E0, D_800753EC);
        D_800753EC = 0;
    }
}
