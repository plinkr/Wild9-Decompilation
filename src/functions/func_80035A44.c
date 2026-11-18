// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_80035A44(void* arg0) {
    s32 temp_lo;
    s32 temp_v0;
    void* temp_a2;

    temp_a2 = M2C_FIELD(M2C_FIELD(arg0, void**, 0x44), void**, 0x10);
    temp_lo =
        M2C_FIELD(temp_a2, s32*, 0x1B4) *
        (M2C_FIELD(D_8007782C, u8*, 0) | (M2C_FIELD(D_8007782C, s8*, 1) << 8));
    D_8007782C += 2;
    M2C_FIELD(temp_a2, s32*, 0x190) =
        (s32)(M2C_FIELD(temp_a2, s32*, 0x190) | 0x10000000);
    temp_v0 = temp_lo >> 8;
    M2C_FIELD(temp_a2, s32*, 0x200) = temp_v0;
    M2C_FIELD(temp_a2, s32*, 0x1FC) = temp_v0;
    return 1;
}
