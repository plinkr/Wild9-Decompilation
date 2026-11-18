// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_8001F7B4(void) {
    s32 a = D_80077568;
    s32 b = D_8007756C;
    s32 r;

    r = ((a >> 1) | (a << 31)) ^ b;
    D_80077568 = r;
    D_8007756C = (b | r) * D_80077564;
    return r;
}
