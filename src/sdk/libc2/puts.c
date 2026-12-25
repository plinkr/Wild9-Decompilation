// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBC2 PUTS.OBJ. Its string literal replaces the label D_800694F8
// (config/unit_labels.txt).
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libc2_puts.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

// The version record of the library ("Ps", library 2, 4.2), which nothing
// reads. Its place, after SPRINTF's data and before VMODE's, leaves MEMMOVE,
// PUTS and two assembly objects; PUTS is a choice.
static s32 D_80075408[2] = {0x21027350, 0x004237AD};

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
