// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"

void func_80039CEC(s32 count) {
    D_80077670 = 1;
    D_80077A74 = 1;
    D_80069D88[0] = 0x60;
    D_80069D88[1] = 0x20;
    D_80069D88[2] = 0x20;
    D_80077974 = count;
    D_800779E0 = 0;
    D_800779E8 = 0;
    D_80077464 = 0xE6;
    D_80077468 = 0;
    D_8007746C = 0;
}
