// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Starts reading `size` bytes of the memory card file `name` into `buf`;
// returns 5 while another file is open.
s32 func_800560D8(char* name, s32 chan, u8* buf, s32 size) {
    if (D_800776C4 != -1) {
        return 5;
    }
    strcpy(D_8007C120, name);
    D_80077A88 = 12;
    D_80077860 = 4;
    D_800776C8 = chan;
    D_800777A0 = size;
    D_80077B4C = buf;
    D_80077B6C = 0;
    D_800778A0 = 6;
    return func_80055D20();
}
