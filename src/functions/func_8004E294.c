// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_8004E294(Entity* ent, EntityData* data, func_80043764_Spot* spot) {
    s32 vel[3];
    D_80077B14_Node* node;

    if (!(D_8007755C & 1)) {
        vel[0] = ((func_8001F7B4() & 0xF) - 8) << 12;
        vel[1] = ((func_8001F7B4() & 0xF) + 0x10) << 12;
        vel[2] = (((func_8001F7B4() & 0xF) - 8) << 12) + 0x18000;
        func_80022780(vel, data->unk2CC.unk34);
        node = func_80027B64(7, spot->unk4, vel, 0x24);
        if (node != NULL) {
            node->unk12 = 0x40;
            node->unkC.c.r = 0x20;
            node->unkC.c.g = 0x30;
            node->unkC.c.b = 0x20;
            node->unkC.c.unk3 = -1;
            node->unk10 = -1;
            node->unk11 = -1;
            node->sprite->unk4 = func_8001F820(0x100, 0x200);
        }
    }
}
