// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "rng.h"

void func_8004637C(void) {
    EntityData* data;

    func_8003C13C(D_800779F0);
    data = D_800779F0->data;
    data->props.rot[1].angle = 0x154;
    data->props.hitPoints = 999;
    data->props.unk45 = 0;
    D_80077924 = 0;
    data->props.flags |= 0x40;
    data->flags.half[0] &= ~4;
    memset(D_8007D3C0, 0, 0xC);
    memset(&D_8007F618, 0, sizeof(D_8007F618));
    memset(D_8007AFA8, 0, 0xC);
    memset(&D_8007BF50, 0, sizeof(D_8007BF50));
    D_80077838 = 0;
    D_80077C08[0] = 0;
    D_80077C08[1] = 0xE0;
    D_80077C08[2] = -0x1580;
    D_8007BF40[0] = 0;
    D_8007BF40[1] = -400;
    D_8007BF40[2] = -404;
    D_800778D0 = 0;
    D_800779D0 = 0;
    D_800777F8 = 0;
    D_80077914 = 0;
    D_800779D4 = 0;
    D_80077B00 = -1;
    D_80077AE8 = 0;
    D_80077840 = 0;
    D_80077BC0 = 0;
    func_800460F4(&D_8007C828);
    D_8007C828.unk34 = 0;
    D_8007C828.unk0 = -0x116;
    D_8007C828.unk4 = 0x28A;
    D_8007C828.unk8 = 500;
    D_80077A6C = 0;
    D_80077A70 = 0;
    D_800779C4 = 0;
    D_80077854 = 0;
    D_80077B28 = 0;
    D_80077764 = 0;
    D_80077824 = 0;
    D_80077BEC = 0;
    D_80077930 = 1;
    ENTITY_SET_UNKB8(data, 0x11);
    D_80077880 = -1;
    D_80077790 = 0;
    D_8007780C = 0;
    D_800778D8 = -1;
    D_80077B20 = 0;
    D_80077AF4 = 0;
    D_80077784 = (RngNext() & 0x20) + 0x10;
    D_80077BFC = 5;
    func_80045F5C();
    func_80046164();
    D_80077C00 = NULL;
}
