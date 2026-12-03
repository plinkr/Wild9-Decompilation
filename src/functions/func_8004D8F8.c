// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

void func_8004D8F8(Entity* ent, EntityData* data, func_80043764_Spot* spot) {
    s32 vel[3];
    D_80077B14_Node* node;

    if ((func_8001F7B4() & 0xFF) < 0x80) {
        vel[0] = 0;
        vel[1] = (func_8001F7B4() & 0x7F000) - 0xC0000;
        vel[2] = 0;
        node = func_80027B64(1, spot->unk4, vel, 0);
        if (node != NULL) {
            node->unk30 = 0x4000;
            node->unkC.c.r = -0x80 - (func_8001F7B4() & 0x1F);
            node->unkC.c.g = -0x80 - (func_8001F7B4() & 0x1F);
            node->unkC.c.b = -0x80 - (func_8001F7B4() & 0x1F);
            node->unkC.c.step[0] = -(func_8001F7B4() & 7);
            node->unkC.c.step[1] = -8 - (func_8001F7B4() & 7);
            node->unkC.c.step[2] = -(func_8001F7B4() & 7);
        }
    }
}
