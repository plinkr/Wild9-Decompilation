// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_80039D4C(void) {
    s32 phase1;
    s32 phase2;
    s32 sine;
    s32 value;
    s32 count;

    if (D_80077670 == 0) {
        return;
    }
    phase1 = D_800779E8;
    D_80077468 = D_8006FE08[D_800779E0 & 0xFFF] >> 26;
    D_8007746C = D_8006FE08[phase1 & 0xFFF] >> 26;
    D_80077464 = (D_8006FE08[D_80077A34 & 0xFFF] >> 24) + 0x100;
    D_80069D88[1] = (D_8006FE08[D_80077A34 & 0xFFF] >> 24) + 0x20;
    D_80069D88[2] = (D_8006FE08[D_80077A34 & 0xFFF] >> 24) + 0x20;
    phase1 = (phase1 - 0x6C) & 0xFFF;
    phase2 = (phase1 + 0xA4) & 0xFFF;
    sine = D_8006FE08[phase2] >> 16;
    D_800779E0 = (D_800779E0 + 0x38) & 0xFFF;
    D_800779E8 = phase1;
    D_80077A34 = phase2;
    sine = sine >= 0 ? sine : -sine;
    value = (sine >> 5) + 0x40;
    if (value > 0xFF) {
        value = 0xFF;
    }
    func_8001DA34(0, 3, value);
    func_8001DA70(0, 3, 0x50);
    if (--D_80077974 < 0) {
        count = 0;
        D_80069D88[0] += D_80077974 * 8;
        D_80069D88[1] += D_80077974 * 8;
        D_80069D88[2] += D_80077974 * 8;
        if (D_80069D88[0] < 0) {
            D_80069D88[0] = 0;
            count = 1;
        }
        if (D_80069D88[1] < 0) {
            D_80069D88[1] = 0;
            count++;
        }
        if (D_80069D88[2] < 0) {
            D_80069D88[2] = 0;
            count++;
        }
        if (count == 3) {
            D_80077A74 = -2;
            D_80077670 = 0;
        }
    }
}
