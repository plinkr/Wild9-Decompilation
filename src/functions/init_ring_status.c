// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

/**
 * Clears the first word of `count` 32-byte entries of D_80080F3C, starting at
 * entry `first`.
 */
void init_ring_status(u32 first, u32 count) {
    u32 i = 0;
    u8* entry;

    // A `for` loop makes GCC 2.7.2 keep a stack frame for the counter.
    if (count != 0) {
        do {
            // Adding the offset in its own statement frees the store for the
            // loop branch's delay slot.
            entry = D_80080F3C;
            entry += (i++ + first) * 0x20;
            *(s32*)entry = 0;
        } while (i < count);
    }
}
