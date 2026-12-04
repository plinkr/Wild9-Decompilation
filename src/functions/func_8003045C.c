// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

s32 func_8003045C(s32 arg0) {
    switch (arg0) {
    case 0:
        return D_80077710->unkC.c.r;
    case 1:
        return D_80077710->unkC.c.g;
    case 2:
        return D_80077710->unkC.c.b;
    case 3:
        return D_80077710->unkC.c.step[0];
    case 4:
        return D_80077710->unkC.c.step[1];
    case 5:
        return D_80077710->unkC.c.step[2];
    case 6:
        return D_80077710->unk14;
    case 7:
        return D_80077710->unk18;
    case 8:
        return D_80077710->unk1C;
    case 9:
        return D_80077710->unk20;
    case 10:
        return D_80077710->unk24;
    case 11:
        return D_80077710->unk28;
    case 12:
        return D_80077710->unk2C;
    case 13:
        return D_80077710->unk30;
    case 14:
        return D_80077710->unk34;
    case 15:
        return D_80077710->unk44;
    case 16:
        return D_80077710->unkC.c.unk6;
    case 17:
        return D_80077710->unk38;
    case 18:
        return D_80077710->unk3A;
    case 19:
        return D_80077710->unk3C;
    case 20:
        return D_80077710->unk3E;
    case 21:
        return D_80077710->unk40;
    case 22:
        return D_80077710->unk42;
    case 32:
        return D_80077710->unkA;
    case 23:
        return D_80077710->sprite->unk4;
    case 24:
        return D_80077710->sprite->unk2;
    case 39:
        return D_80077710->sprite->unk0;
    case 40:
        return D_80077710->sprite->unkC;
    }
    return 0;
}
