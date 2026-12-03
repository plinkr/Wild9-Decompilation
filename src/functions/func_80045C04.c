// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_80045C04(s32* arg0) {
    s32 offset[3];
    s32 pos[3];
    D_80077B14_Node* node;

    if (--D_80077BFC > 0) {
        return;
    }
    offset[0] = 0;
    offset[1] = 0;
    offset[2] = -0x40000;
    pos[0] =
        (D_80077C08[0] + D_8007BF40[0] + ((func_8001F7B4() & 0x1FF) - 0x100))
        << 12;
    pos[1] =
        (D_80077C08[1] + D_8007BF40[1] + ((func_8001F7B4() & 0x1FF) - 0x100))
        << 12;
    pos[2] = (D_80077C08[2] + 1500) << 12;
    node = func_80027B64(0x52, pos, offset, 5);
    if (node != NULL) {
        node->sprite->unk4 = 5;
        node->unkC.c.r = 0x80;
        node->unkC.c.g = 0x80;
        node->unkC.c.b = 0x80;
        node->unk4C = func_80045B94;
    }
    D_80077BFC = 5;
}
