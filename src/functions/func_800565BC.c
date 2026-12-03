// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

s32 func_800565BC(void) {
    s32 scaled;
    s32 total;
    s32 value;

    scaled = (D_80077B6C + D_80077890) * 255;
    total = D_800777A0 + 640;
    value = scaled / (total + D_800777D0 * 128);
    if (value <= 0) {
        value = 1;
    }
    if (value >= 256) {
        value = 255;
    }
    return value;
}
