// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

s32 func_80054DF0(s32 mode, Entity* ent, EntityData* data) {
    switch (mode) {
    case 0:
        D_800777F4 = func_8004F5F4(0x33, 0x3FFF, 0x40, 1);
        D_80077A50 = 0;
        D_8007778C = 0;
        D_800778A4 = 150;
        if (D_8007B350.vars.unk8 > 0) {
            D_800778A4 = 300;
        }
        return 1;
    case 1:
        func_80050024(D_800777F4, 0x33, 0x3FFF, 0x40, 0x7F);
        D_8007778C = 1;
        data->pauseDraw = func_80054AB4;
        func_80054AB4(ent);
        if (D_800778A4 != 0) {
            D_800778A4--;
        }
        if (D_8007B350.vars.unk8 > 0) {
            if (D_8007C788[0].unk4 & 0x20400000) {
                func_8004F5F4(0x30, 0x3FFF, 0x40, 1);
                D_800778A4 = 150;
                D_8007778C = 3;
                D_8007B350.vars.unk50--;
                D_8007B350.vars.unk8--;
                return 1;
            }
        } else if (D_8007C788[0].unk4 & 0x20400000) {
            D_80077A50 = 1;
        }
        if (D_80077A50 != 0 || D_800778A4 <= 0) {
            D_8007B350.vars.unk50 = -1;
            D_8007B350.vars.unk8 = 0;
            D_8007B350.vars.unk18 = 1;
            D_800778A4 = 150;
            D_8007778C = 2;
            return 1;
        }
        return 0;
    case 2:
        data->pauseDraw = func_80054AB4;
        func_80054AB4(ent);
        if (D_800778A4 != 0) {
            D_800778A4--;
        }
        if (D_8007C788[0].unk4 & 0x20400000) {
            D_80077A50 = 1;
        }
        if (D_80077A50 != 0 || D_800778A4 <= 0) {
            D_8007B350.vars.unk110 = 1;
            D_8007B350.vars.nextLevel = 0x29;
        } else {
            func_80050024(D_800777F4, 0x33, 0x3FFF, 0x40, 0x7F);
        }
        return 0;
    }
    return 0;
}
