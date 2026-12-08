// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "frame.h"

void func_8004E294(Entity* ent, EntityData* data, func_80043764_Spot* spot) {
    s32 vel[3];
    D_80077B14_Node* node;

    if (!(g_LogicFrameCount & 1)) {
        vel[0] = ((func_8001F7B4() & 0xF) - 8) << 12;
        vel[1] = ((func_8001F7B4() & 0xF) + 0x10) << 12;
        vel[2] = (((func_8001F7B4() & 0xF) - 8) << 12) + 0x18000;
        func_80022780(vel, data->pathState.angle);
        node = func_80027B64(7, spot->unk4, vel, 0x24);
        if (node != NULL) {
            node->unkC.c.unk6 = 0x40;
            node->unkC.c.r = 0x20;
            node->unkC.c.g = 0x30;
            node->unkC.c.b = 0x20;
            node->unkC.c.step[0] = -1;
            node->unkC.c.step[1] = -1;
            node->unkC.c.step[2] = -1;
            node->sprite->unk4 = func_8001F820(0x100, 0x200);
        }
    }
}
