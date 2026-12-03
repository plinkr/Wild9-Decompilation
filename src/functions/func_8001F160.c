// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8001F160(void) {
    if (D_8007B1B8->unk0 & 1) {
        func_8001F2D0();
        D_8007B1B8->unk2 += D_8007B1B8->unk4;
        D_8007B1B8->unk4 += D_8007B1B8->unk6;
        if (D_8007B1B8->unk4 > 0) {
            if (D_8007B1B8->unk2 >= 0x100) {
                D_8007B1B8->unk2 = 0xFF;
                D_8007B1B8->unk0 = 0;
                D_8007B350.vars.unk5C = 0;
            }
        } else {
            if (D_8007B1B8->unk4 > -D_8007B1B8->unk6) {
                D_8007B1B8->unk4 = -D_8007B1B8->unk6 - 1;
            }
            if (D_8007B1B8->unk2 < 0) {
                D_8007B1B8->unk2 = 0;
                D_8007B1B8->unk0 = 0;
            }
        }
    } else if (D_8007B1B8->unk2 == 0) {
        func_8001F2D0();
    }
    switch (D_8007B350.vars.unk30) {
    case -1:
        func_8001F12C();
        D_8007B350.vars.unk30 = 0x80000000;
        D_8007B350.vars.unk5C = 1;
        break;
    case 0:
        break;
    case 1:
        func_8001F100();
        D_8007B350.vars.unk30 = 0x80000000;
        break;
    case 0x80000000:
        if (!(D_8007B1B8->unk0 & 1)) {
            D_8007B350.vars.unk30 = 0;
        }
        break;
    }
}
