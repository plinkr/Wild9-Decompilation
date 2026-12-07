// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "frame.h"

void func_8004E74C(Entity* ent, EntityData* data, func_80043764_Spot* spot) {
    s32 vel[3];
    D_80077B14_Node* node;

    if (!(g_LogicFrameCount & 1)) {
        vel[0] = ((func_8001F7B4() & 0xFF) - 0x80) << 12;
        vel[2] = ((func_8001F7B4() & 0xFF) - 0x80) << 12;
        vel[1] = -(func_8001F7B4() & 0x7F) << 12;
        node = func_80027B64(7, spot->unk4, vel, 0x24);
        if (node != NULL) {
            node->unkC.c.unk6 = 0x40;
            node->unkC.c.r = 0x60;
            node->unkC.c.g = 0x80;
            node->unkC.c.b = 0x60;
            node->unkC.c.step[0] = -8;
            node->unkC.c.step[1] = -8;
            node->unkC.c.step[2] = -8;
            node->unk30 = 0x8000;
            node->sprite->unk4 = func_8001F820(0x100, 0x200);
        }
    }
}
