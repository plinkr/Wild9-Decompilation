// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"

void func_8003C398(void) {
    D_80077AD0[0] = 0x4000;
    D_80077AD0[1] = -0xD48;
    D_80077AD0[2] = 0;
    if (D_80077A44 == &D_8006FA94) {
        D_8007D3A8[0]->sprite->unk4 = 0xA00;
    } else {
        D_8007D3A8[0]->sprite->unk4 = 0x66;
    }
    D_8007D3A8[1]->sprite->unk4 = 0xA00;
    D_8007D3A8[2]->sprite->unk4 = 0x300;
    D_8007D3A8[3]->sprite->unk4 = 0xB4;
    D_8007D3A8[4]->sprite->unk4 = 0x6E;
    D_8007D3A8[5]->sprite->unk4 = 0x3C;
}
