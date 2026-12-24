// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBC2 STRCPY.OBJ.
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libc2_strcpy.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "functions.h" // IWYU pragma: keep

char* strcpy(char* dst, char* src) {
    char* ret;

    if ((dst == 0) || (src == 0)) {
        return 0;
    }
    ret = dst;
    while ((*dst++ = *src++) != 0) {
    }
    return ret;
}
