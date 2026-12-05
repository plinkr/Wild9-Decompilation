// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

/**
 * Clears the first word (id and type) of `count` sector headers (StHEADER, 8
 * words each) of the ring D_80080F3C, from entry `first`.
 */
void init_ring_status(u32 first, u32 count) {
    u32 i;
    u32* entry;

    for (i = 0; i < count; i++) {
        entry = D_80080F3C + (i + first) * 8;
        *entry = 0;
    }
}
