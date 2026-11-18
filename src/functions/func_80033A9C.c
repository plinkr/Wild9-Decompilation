// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_80033A9C(void* arg0) {
    s32 temp_lo;
    void* temp_a2;

    temp_a2 = M2C_FIELD(M2C_FIELD(arg0, void**, 0x44), void**, 0x10);
    temp_lo =
        M2C_FIELD(temp_a2, s32*, 0x198) *
        (M2C_FIELD(D_8007782C, u8*, 0) | (M2C_FIELD(D_8007782C, s8*, 1) << 8));
    D_8007782C += 2;
    M2C_FIELD(temp_a2, s32*, 0x190) =
        (s32)(M2C_FIELD(temp_a2, s32*, 0x190) | 0x20000000);
    M2C_FIELD(temp_a2, s32*, 0x220) = (s32)(temp_lo >> 8);
    return 1;
}
