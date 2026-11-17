// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

/**
 * SpuSetTransferMode: stores the mode and whether it is the I/O mode (1).
 */
s32 func_8005E4C4(s32 mode) {
    s32 io;

    // Neither `io = mode == 1` nor an if chain gives the original branches.
    switch (mode) {
    case 0:
        io = 0;
        break;
    case 1:
        io = 1;
        break;
    default:
        io = 0;
        break;
    }

    D_80075DF8 = mode;
    D_80075E84 = io;
    return io;
}
