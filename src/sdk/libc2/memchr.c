// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBC2 MEMCHR.OBJ.

#include "types.h"
#include "functions.h" // IWYU pragma: keep

void* memchr(u8* s, u8 c, s32 n) {
    if ((s == 0) || (n <= 0)) {
        return 0;
    }
    while (--n >= 0) {
        if (*s++ == c) {
            return s - 1;
        }
    }
    return 0;
}
