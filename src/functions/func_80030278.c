// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Sets the member `field` selects of the particle node D_80077710 or of its
// sprite.
void func_80030278(s32 field, s32 value) {
    switch (field) {
    case 0:
        D_80077710->unkC.c.r = value;
        break;
    case 1:
        D_80077710->unkC.c.g = value;
        break;
    case 2:
        D_80077710->unkC.c.b = value;
        break;
    case 3:
        D_80077710->unkC.c.step[0] = value;
        break;
    case 4:
        D_80077710->unkC.c.step[1] = value;
        break;
    case 5:
        D_80077710->unkC.c.step[2] = value;
        break;
    case 6:
        D_80077710->unk14 = value;
        break;
    case 7:
        D_80077710->unk18 = value;
        break;
    case 8:
        D_80077710->unk1C = value;
        break;
    case 9:
        D_80077710->unk20 = value;
        break;
    case 10:
        D_80077710->unk24 = value;
        break;
    case 11:
        D_80077710->unk28 = value;
        break;
    case 12:
        D_80077710->unk2C = value;
        break;
    case 13:
        D_80077710->unk30 = value;
        break;
    case 14:
        D_80077710->unk34 = value;
        break;
    case 15:
        D_80077710->unk44 = value;
        break;
    case 16:
        D_80077710->unkC.c.unk6 = value;
        break;
    case 17:
        D_80077710->unk38 = value;
        break;
    case 18:
        D_80077710->unk3A = value;
        break;
    case 19:
        D_80077710->unk3C = value;
        break;
    case 20:
        D_80077710->unk3E = value;
        break;
    case 21:
        D_80077710->unk40 = value;
        break;
    case 22:
        D_80077710->unk42 = value;
        break;
    case 32:
        D_80077710->unkA = value;
        break;
    case 33:
        D_80077710->sprite->unk18 = D_8007C8C0[value].obj;
        break;
    case 23:
        D_80077710->sprite->unk4 = value;
        break;
    case 24:
        D_80077710->sprite->unk2 = value;
        break;
    case 39:
        D_80077710->sprite->unk0 = value;
        break;
    case 36:
        D_80077710->unk4C = D_8006E72C[value];
        break;
    case 40:
        D_80077710->sprite->unkC = value;
        break;
    }
}
