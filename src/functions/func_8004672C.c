// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_8004672C(D_8007C828_Type* data, s32 arg1) {
    // Two words are used; the ROM's frame has room for three.
    s32 pos[3];
    s32 diff;

    data->unk78 = 0;
    data->unk0 += data->unk10 >> 3;
    data->unk4 += data->unk14 >> 3;
    if (data->unk6C > 0) {
        data->unk6C--;
    }
    if (data->unk64 == 0) {
        pos[0] = data->unk0;
        pos[1] = data->unk4;
        if (func_80046630(data, &pos[0], &pos[1])) {
            data->unk78 |= 2;
        }
        data->unk0 += (pos[0] - data->unk0) >> 3;
        data->unk4 += (pos[1] - data->unk4) >> 3;
        if (data->unk4C != 0) {
            data->unk54 += data->unk58;
            if ((data->unk54 & 0xFFF) == 0) {
                data->unk4C--;
                if (data->unk4C == 0) {
                    data->unk58 = 0;
                }
            }
        }
        if (data->unk50 != 0) {
            data->unk5C += data->unk60;
            if ((data->unk5C & 0xFFF) == 0) {
                data->unk50--;
                if (data->unk50 == 0) {
                    data->unk60 = 0;
                }
            }
        }
        if (data->unk68 == 0) {
            if (data->unk70 > 0) {
                diff = data->unk8 - (data->unk74 - 500);
                if (diff > 20) {
                    data->unk8 -= 20;
                } else if (diff < -20) {
                    data->unk8 += 20;
                } else {
                    data->unk8 = data->unk74 - 500;
                }
                data->unk70--;
            } else {
                diff = data->unk8 - data->unk74;
                if (diff > 20) {
                    data->unk8 -= 20;
                } else if (diff < -20) {
                    data->unk8 += 20;
                } else {
                    data->unk8 = data->unk74;
                }
            }
        }
    } else {
        data->unk8 += 5;
    }
    if (arg1 == 1) {
        if (data->unk3C != 0 && data->unk58 == 0 && data->unk60 == 0) {
            data->unk78 |= 1;
            func_8004F5F4(
                D_80077834[data->unk20->unk160[0]]->unk10, 0x3FFF, 0x40, 1);
            if (D_8007C828.unk68 == 0 && D_8007F630.unk68 == 0) {
                data->unk70 = 20;
            }
            if (data == &D_8007C828) {
                if (D_8007F630.unk70 >= 2) {
                    D_8007F630.unk70 = 1;
                    D_80077868 = D_8007B350.vars.difficulty == DIFFICULTY_EASY
                                     ? 0x80
                                     : 0x40;
                }
            } else if (D_8007C828.unk70 >= 2) {
                D_8007C828.unk70 = 1;
            }
        }
        switch (data->unk3C) {
        case 3:
            data->unk4C = 2;
            data->unk58 = 0x100;
            break;
        case 2:
        case 6:
            data->unk50 = 2;
            data->unk60 = 0x100;
            break;
        case 1:
        case 5:
        case 7:
            data->unk50 = 2;
            data->unk60 = -0x100;
            break;
        case 4:
            data->unk4C = 2;
            data->unk58 = -0x100;
            break;
        }
    }
    data->unk3C = 0;
}
