// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

void func_8004DFDC(Entity* ent, EntityData* data, func_80043764_Spot* spot) {
    s32 vel[3];
    D_80077B14_Node* node;

    if ((func_8001F7B4() & 0xF) == 0) {
        vel[0] = ((func_8001F7B4() & 0x7F) - 0x40) << 12;
        vel[1] = -((func_8001F7B4() & 0x7F) + 0x80) << 12;
        vel[2] = ((func_8001F7B4() & 0x7F) - 0x40) << 12;
        node = func_80027B64(0xE, spot->unk4, vel, 0x24);
        if (node != NULL) {
            node->unk12 = 0x1E;
            node->unkC.c.r = 0x80;
            node->unkC.c.g = 0x80;
            node->unkC.c.b = 0xFF;
            node->unkC.c.unk3 = -8;
            node->unk10 = -8;
            node->unk11 = -0x10;
            node->unk30 = 0x10000;
        }
    }
}
