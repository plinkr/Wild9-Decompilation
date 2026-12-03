// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

void func_8004DF78(Entity* ent, EntityData* data, func_80043764_Spot* spot) {
    s32 vel[3];
    D_80077B14_Node* node;

    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    node = func_80027B64(7, spot->unk4, vel, 0x20);
    if (node != NULL) {
        node->unkC.c.r = 0x80;
        node->unkC.c.g = 0x40;
        node->unkC.c.b = 0x40;
        node->unkC.c.step[0] = -0x10;
        node->unkC.c.step[1] = -0x10;
        node->unkC.c.step[2] = -0x10;
    }
}
