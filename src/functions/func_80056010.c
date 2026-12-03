// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Retries opening the memory card file D_8007C120 for the pending read (4)
// or write (8) of D_80077860.
s32 func_80056010(void) {
    if (D_80077A88 <= 0) {
        return D_800778A0;
    }
    D_80077A88--;
    if ((D_80077860 & 0xC) == 4) {
        D_800776C4 = open(D_8007C120, 0x8001);
    } else if ((D_80077860 & 0xC) == 8) {
        func_80055F24();
        D_800776C4 = open(D_8007C120, 0x8002);
    } else {
        D_800776C4 = -1;
    }
    if (D_800776C4 == -1) {
        D_800778A0 = 5;
        return 7;
    }
    D_800777D0 = 1;
    D_80077890 = 0x200;
    D_80077B6C = 0;
    D_80077860 &= ~0x71;
    return 0;
}
