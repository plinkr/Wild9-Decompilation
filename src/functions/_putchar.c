// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libc2_putchar.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
void _putchar(s8 c) {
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
