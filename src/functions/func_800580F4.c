// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"

/**
 * Clears `count` words at `dst`.
 */
void func_800580F4(s32* dst, s32 count) {
    s32 i = count - 1;

    // A `for` loop makes GCC 2.7.2 keep a stack frame for the counter.
    if (count != 0) {
        do {
            *dst++ = 0;
        } while (--i != -1);
    }
}
