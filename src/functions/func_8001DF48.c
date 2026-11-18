// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

s32 func_8001DF48(s32 value, s32 range) {
    s32 inside;

    value -= 0x80;
    if (range == 0x80) {
        inside = (u32)(value + 0x22) < 0x45;
    } else {
        inside = (u32)(value + 0x20) < 0x41;
    }
    if (inside) {
        value = 0;
    }
    return value;
}
