// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

s32 func_80054810(s32 mode, Entity* ent, EntityData* data) {
    s32 result;

    D_8007778C = mode;
    switch (mode) {
    case 0:
        D_80077A50 = 0;
        D_8007D2B0[0] = D_8007B350.vars.unk8 << 8;
        if (D_8007B350.vars.unk54 != 0) {
            D_800777F4 = func_8004F5F4(0x31, 0x3FFF, 0x40, 1);
        }
        return 1;
    case 1:
    case 2:
    case 3:
    case 4:
        result = func_80054528(mode - 1, ent, data, 0x15);
        if (result == 1 && mode == 4 && D_8007B350.vars.unk58 != 0) {
            D_800777F4 = func_8004F5F4(0x31, 0x3FFF, 0x40, 1);
        }
        return result;
    case 5:
    case 6:
    case 7:
    case 8:
        return func_80054528(mode - 5, ent, data, 0x16);
    case 9:
        func_8005448C(ent, data);
        if (D_800778A4 > 0) {
            return 0;
        }
        if (D_8007D2B0[0] != D_8007B350.vars.unk8 << 8) {
            return 0;
        }
        D_8007B350.vars.unk110 = 1;
        D_8007B350.vars.nextLevel = 0x29;
        return 1;
    case 10:
        func_8005448C(ent, data);
        break;
    }
    return 0;
}
