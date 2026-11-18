// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_80036B50(void* arg0) {
    u16 var_v0;
    u8 temp_v1;
    void* temp_a0;

    temp_v1 = *D_8007782C;
    D_8007782C += 1;
    temp_a0 = M2C_FIELD(M2C_FIELD(arg0, void**, 0x44), void**, 0x10);
    if (temp_v1 & 0xFF) {
        var_v0 = M2C_FIELD(temp_a0, u16*, 4) & 0xFFFB;
    } else {
        var_v0 = M2C_FIELD(temp_a0, u16*, 4) | 4;
    }
    M2C_FIELD(temp_a0, u16*, 4) = var_v0;
    return 1;
}
