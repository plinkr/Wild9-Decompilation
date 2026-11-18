// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

void func_800325E8(void* arg0) {
    void* temp_a1;

    temp_a1 = M2C_FIELD(arg0, void**, 0x44);
    M2C_FIELD(arg0, s32*, 0x1C) = func_80054810(
        M2C_FIELD(arg0, s32*, 0x18), temp_a1, M2C_FIELD(temp_a1, s32*, 0x10));
}
