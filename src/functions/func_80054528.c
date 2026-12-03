// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

s32 func_80054528(s32 mode, Entity* ent, EntityData* data, s32 index) {
    switch (mode) {
    case 0:
        if (D_80077A50 == 1) {
            D_80077A50 = 0;
        }
        func_8005448C(ent, data);
        func_800538C8(D_80080F28, D_8007B350.words[index], 7);
        if (D_80077A50 != 0 ||
            D_80080F28[0] >= (D_8007B350.words[index] << 8)) {
            D_80080F28[0] = D_8007B350.words[index] << 8;
            if (D_80077A50 != 0) {
                D_80080F28[0] = 0;
            }
            D_800778A4 = 90;
            if (D_8007B350.words[index] == 99) {
                D_8007B350.vars.unk8++;
            }
            return 1;
        }
        func_80050024(D_800777F4, 0x31, 0x3FFF, 0x40, 0x7F);
        return 0;
    case 1:
        func_8005448C(ent, data);
        if (D_800778A4 == 60) {
            func_8004F5F4(
                D_8007B350.words[index] < 99 ? 0x2F : 0x30, 0x3FFF, 0x40, 1);
        }
        if (D_800778A4 <= 0 && D_8007B350.words[index] != 0 &&
            D_8007B350.words[index] < 99) {
            D_800777F4 = func_8004F5F4(0x31, 0x3FFF, 0x40, 1);
        }
        if (D_80077A50 == 0 && D_800778A4 > 0) {
            break;
        }
        return 1;
    case 2:
        func_8005448C(ent, data);
        if (D_8007B350.words[index] == 99) {
            func_800538C8(D_80080F28, 100, -5);
        } else {
            func_80050024(D_800777F4, 0x31, 0x3FFF, 0x40, 0x7F);
            func_800538C8(D_80080F28, 0, 9);
        }
        if (D_80077A50 != 0 || D_80080F28[0] == 0 || D_80080F28[0] == 0x6400) {
            D_80080F28[0] = 0;
            D_800778A4 = 90;
            return 1;
        }
        return 0;
    case 3:
        func_8005448C(ent, data);
        if (D_80077A50 != 0 || D_800778A4 <= 0) {
            D_800778A4 = 90;
            return 1;
        }
        return 0;
    }
    return 0;
}
