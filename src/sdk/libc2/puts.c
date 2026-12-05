// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBC2 PUTS.OBJ as one translation unit (UNITS in the Makefile); its string
// literal replaces the label D_800694F8 (config/unit_labels.txt).
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libc2_puts.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

// The body is written out, not included from src/functions/puts.c: that
// file names the literal D_800694F8, since a function built on its own
// cannot bring .rodata.
void puts(char* s) {
    s8 c;

    if (s == 0) {
        s = "<NULL>";
    }
    while ((c = *s++) != 0) {
        _putchar(c);
    }
    _putchar_flash();
}
