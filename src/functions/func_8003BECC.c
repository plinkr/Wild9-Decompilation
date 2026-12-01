// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

// Reads a little-endian 32-bit value from the D_8007782C stream.
u32 func_8003BECC(void) {
    u8* cursor = D_8007782C;
    u32 value =
        cursor[0] | (cursor[1] << 8) | (cursor[2] << 16) | (cursor[3] << 24);

    D_8007782C = cursor + 4;
    return value;
}
