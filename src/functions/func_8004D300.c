// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8004D300(Entity* ent, EntityData* data, EntityPoint* spot) {
    D_80077B14_Node* node;

    node = func_80027AD8(0);
    if (node != NULL) {
        func_800278E0(node->sprite, 3);
        node->unk14 = spot->pos[0];
        node->unk18 = spot->pos[1];
        node->unk1C = spot->pos[2];
        if (data->props.unk45 == -1) {
            node->sprite->unkC |= 1;
        }
    }
}
