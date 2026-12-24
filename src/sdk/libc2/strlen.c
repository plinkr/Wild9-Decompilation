// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBC2 STRLEN.OBJ.
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libc2_strlen.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h" // IWYU pragma: keep

s32 strlen(char* s) {
    s32 n = 0;

    if (s == 0) {
        return 0;
    }
    while (*s++) {
        n++;
    }
    return n;
}
