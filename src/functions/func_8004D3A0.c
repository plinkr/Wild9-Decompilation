// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8004D3A0(Entity* ent, EntityData* data, func_80043764_Spot* spot) {
    D_80077B14_Node* node;

    node = func_80027AD8(0);
    if (node != NULL) {
        func_800278E0(node->sprite, 0x11);
        node->unkC.c.r = 0x20;
        node->unkC.c.b = 0x20;
        node->unk14 = spot->unk4[0];
        node->unk18 = spot->unk4[1];
        node->unk1C = spot->unk4[2];
        if (data->unk190.unk45 == -1) {
            node->sprite->unkC |= 1;
        }
    }
}
