// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBC2 STRCAT.OBJ.
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libc2_strcat.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "functions.h" // IWYU pragma: keep

char* strcat(char* dst, char* src) {
    char* ret;

    if ((dst == 0) || (src == 0)) {
        return 0;
    }
    if (dst + strlen(dst) != src + strlen(src)) {
        ret = dst;
        while (*dst++ != 0) {
        }
        dst--;
        while ((*dst++ = *src++) != 0) {
        }
        return ret;
    }
    return 0;
}
