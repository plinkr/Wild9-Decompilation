// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libc2_putchar.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#ifndef WILD9_PSYQ_LIBC2_PUTCHAR_H
#define WILD9_PSYQ_LIBC2_PUTCHAR_H

#include "types.h"
#include "functions.h"
#include "globals.h"

// PUTCHAR.OBJ's _putchar and _putchar_flash, which putchar has inlined.
static inline void putchar_add(s8 c) {
    switch (c) {
    case '\n':
        _putchar('\r');
        D_800753E8 = 0;
        break;
    case '\t':
        do {
            _putchar(' ');
        } while (D_800753E8 & 7);
        return;
    default:
        if (D_80075359[(u8)c] & 0x97) {
            D_800753E8++;
        }
        break;
    }
    if (D_800753EC >= 32) {
        write(1, D_800784E0, D_800753EC);
        D_800753EC = 0;
    }
    D_800784E0[D_800753EC++] = c;
}

static inline void putchar_flash(void) {
    if (D_800753EC > 0) {
        write(1, D_800784E0, D_800753EC);
        D_800753EC = 0;
    }
}

#endif
