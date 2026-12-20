// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "rng.h"

void func_8003CA88(void) {
    EntityData* data = D_800778E4->data;

    data->props.hitPoints = 999;
    data->flags.half[0] |= 0x100;
    data->props.flags &= ~0x80;
    D_80077AEC = RngRange(0x10, 0x40);
    D_800779B8 = D_80077A44->unk48;
    D_80077870 = (RngNext() & 1) ? 0x200 : -0x200;
    D_80077994 = 0;
    D_80077A8C = 0;
    D_80077BBC = 0;
    D_800778D4 = 0;
    D_800777C8 = 0;
    D_80077788 = 0;
    D_80077B70 = 0;
    D_80077998 = 0;
    D_80077B2C = 0;
    D_80077B50 = -200;
    D_80077A08 = 0;
    D_80077A18 = 0;
    D_800779CC = 0;
    D_800777B8 = 0;
    D_800779D0 = 0;
    D_800777A4 = D_80077808;
    D_8007B2D0[0] = D_8007BF40[0];
    D_8007B2D0[1] = D_8007BF40[1] - 0xA0;
    D_8007B2D0[2] = D_8007BF40[2] + 0x1000;
    D_800777C0 = D_800778B8 * 4;
    memset(&D_8007BF50, 0, sizeof(D_8007BF50));
    memset(D_8007AFA8, 0, 0xC);
    memset(D_8007D3C0, 0, 0xC);
    memset(&D_8007F618, 0, sizeof(D_8007F618));
    data->pathState.x = D_80077C08[0] << 12;
    data->pathState.y = D_80077C08[1] << 12;
    D_800777B0 = data->props.axisScale[0];
    data->pathState.z = D_80077C08[2] << 12;
    data->unk160[0] = 0;
    func_8003C13C(D_800778E4);
    if (D_80077A44 == &D_8006F8B4) {
        func_8003C174(D_800778E4, -1, 0xE);
    } else if (D_80077A44 == &D_8006F9A4) {
        func_8003C174(D_800778E4, -1, 0x13);
    } else if (D_80077A44 == &D_8006FB84) {
        func_8003C174(D_800778E4, -1, 9);
    }
    if (D_80077A44->unk4C == 1) {
        data = D_80077928->data;
        data->flags.half[0] |= 0x100;
        data->props.flags &= ~0xC0;
        data->pathState.x = D_80077C08[0] << 12;
        data->pathState.y = D_80077C08[1] << 12;
        data->pathState.z = D_80077C08[2] << 12;
        data->unk160[0] = 1;
        func_8003C104(D_80077928);
        if (D_80077A44 == &D_8006F9A4) {
            func_8003C174(D_80077928, 0x13, -1);
        } else if (D_80077A44 == &D_8006FB84) {
            func_8003C174(D_80077928, 9, -1);
        }
    }
}
