// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

s32 func_800551B8(s32 arg0) {
    // The elapsed time reuses the parameter: the ROM keeps both in $s0.
    arg0 = (GetRCnt(0xF2000001) << 6) - arg0;
    if (arg0 < 0) {
        arg0 += 0x400000;
    }
    return arg0;
}
