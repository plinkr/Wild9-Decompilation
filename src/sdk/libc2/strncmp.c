// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBC2 STRNCMP.OBJ.
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libc2_strncmp.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h" // IWYU pragma: keep

s32 strncmp(char* s1, char* s2, s32 n) {
    if ((s1 == 0) || (s2 == 0)) {
        if (s1 == s2) {
            return 0;
        }
        if (s1 == 0) {
            return -1;
        }
        return 1;
    }
    while ((--n >= 0) && (*s1 == *s2++)) {
        if (*s1++ == '\0') {
            return 0;
        }
    }
    //! @bug Compares signed characters: 0x80 and above sort before ASCII.
    return n < 0 ? 0 : *s1 - *--s2;
}
