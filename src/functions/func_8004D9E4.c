// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "rng.h"

void func_8004D9E4(Entity* ent, EntityData* data, func_80043764_Spot* spot) {
    s32 vel[3];
    D_80077B14_Node* node;

    if ((RngNext() & 3) == 0) {
        vel[0] = 0;
        vel[1] = 0;
        vel[2] = 0;
        node = func_80027B64(3, spot->unk4, vel, 0);
        if (node != NULL) {
            node->unk30 = 0x4000;
            node->unk2C = -(RngRange(0, 8) << 12);
        }
    }
}
