// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBC2 MEMSET.OBJ.
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libc2_memset.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h" // IWYU pragma: keep

void* memset(void* dst, s8 c, s32 n) {
    s8* p = dst;
    s8* ret;

    if (p == 0) {
        return 0;
    }
    ret = p;
    //! @bug Returns 0, not the block, when n is 0.
    if (n <= 0) {
        return 0;
    }
    while (n > 0) {
        *p++ = c;
        n--;
    }
    return ret;
}
