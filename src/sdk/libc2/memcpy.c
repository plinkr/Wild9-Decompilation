// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBC2 MEMCPY.OBJ.
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libc2_memcpy.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h" // IWYU pragma: keep

void* memcpy(void* dst, void* src, s32 n) {
    u8* d = dst;
    u8* s = src;
    u8* ret;

    if (d == 0) {
        return 0;
    }
    ret = d;
    while (n > 0) {
        *d++ = *s++;
        n--;
    }
    return ret;
}
