// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

void func_80033908(void* arg0, s32 arg1) {
    s32 temp_a1;

    temp_a1 = (s32)(M2C_FIELD(arg0, s32*, 8) * arg1) >> 8;
    if ((M2C_FIELD(arg0, s32*, 0) & 0x80) &&
        (M2C_FIELD(arg0, s8*, 0x45) != 1)) {
        M2C_FIELD(arg0, s32*, 0x50) = (s32)-temp_a1;
    } else {
        M2C_FIELD(arg0, s32*, 0x50) = temp_a1;
    }
    M2C_FIELD(arg0, s32*, 0) = (s32)(M2C_FIELD(arg0, s32*, 0) | 0x08000000);
}
