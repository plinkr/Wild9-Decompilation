// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"

/**
 * Copies `count` words from `src` to `dst`.
 */
void func_80064584(s32* dst, s32* src, u32 count) {
    u32 i = 0;

    // A `for` loop makes GCC 2.7.2 keep a stack frame for the counter.
    if (count != 0) {
        do {
            *dst++ = *src++;
            i++;
        } while (i < count);
    }
}
