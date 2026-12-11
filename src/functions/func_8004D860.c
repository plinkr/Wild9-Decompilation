// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "rng.h"

void func_8004D860(Entity* ent, EntityData* data, func_80043764_Spot* spot) {
    s32 vel[3];
    D_80077B14_Node* node;

    if ((RngNext() & 0xFF) < 0x40) {
        vel[0] = 0;
        vel[1] = -0x20000 - (RngNext() & 0x20000);
        vel[2] = 0;
        node = func_80027B64(3, spot->unk4, vel, 0);
        if (node != NULL) {
            node->unkC.c.step[0] = -8;
            node->unkC.c.step[1] = -8;
            node->unkC.c.step[2] = -8;
            node->unk2C = -(RngRange(0, 8) << 12);
        }
    }
}
