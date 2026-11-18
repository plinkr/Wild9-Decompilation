// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_80025728(s32 arg0) {
    s32 temp_s0;
    void* temp_v0;
    void* temp_v0_2;
    void* temp_v0_3;

    temp_v0 = func_8001E7BC((arg0 * 0x68) + ((arg0 + 0x32) * 2));
    temp_s0 = arg0 * 0x34;
    D_80077B08 = temp_v0;
    temp_v0_2 = temp_v0 + temp_s0;
    D_80077B0C = temp_v0_2;
    temp_v0_3 = temp_v0_2 + temp_s0;
    D_80077AB0 = temp_v0_3;
    D_80077B48 = arg0;
    D_80077AB4 = temp_v0_3 + arg0 + 0x32;
    D_800777CC = 0;
    D_80077A68 = 0;
    D_80077B54 = 0;
}
