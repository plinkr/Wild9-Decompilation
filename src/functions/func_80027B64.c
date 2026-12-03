// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "decomp.h"

// Takes a node from the pool and binds its sprite to sheet `index`; returns
// NULL (and gives the node back) when the sheet slot is empty.
D_80077B14_Node* func_80027B64(s32 index, s32* pos, s32* vel, s32 flags) {
    D_80077B14_Node* node = func_80027AD8(flags);

    if (node != NULL) {
        if (func_800278E0(node->sprite, index) == 0) {
            func_80027C48(node);
            return NULL;
        }
        node->unk14 = pos[0];
        node->unk18 = pos[1];
        node->unk1C = pos[2];
        node->unk20 = vel[0];
        node->unk24 = vel[1];
        node->unk28 = vel[2];
        node->unkC.c.unk6 = node->sprite->unk18->unk4;
        node->unkA = flags;
    }
    return node;
}
