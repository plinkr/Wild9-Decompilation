// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

/**
 * Clears the first word of `count` 32-byte entries of D_80080F3C, starting at
 * entry `first`.
 */
void init_ring_status(u32 first, u32 count) {
    u32 i;
    u8* entry;

    for (i = 0; i < count; i++) {
        entry = (u8*)D_80080F3C + (i + first) * 0x20;
        *(s32*)entry = 0;
    }
}
