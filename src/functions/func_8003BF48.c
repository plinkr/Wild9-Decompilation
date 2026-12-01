// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

// Reads a little-endian signed 32-bit value from the D_8007782C stream.
s32 func_8003BF48(void) {
    u8* cursor = D_8007782C;
    s32 value =
        cursor[0] | (cursor[1] << 8) | (cursor[2] << 16) | (cursor[3] << 24);

    D_8007782C = cursor + 4;
    return value;
}
