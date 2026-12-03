// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

s32 func_8001D1B4(void) {
    s32 result;

    if (!(D_80077894 & 0x10)) {
        result = func_8001CDB0();
    } else {
        result = func_8001C8A8();
    }
    return result;
}
