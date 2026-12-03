// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "decomp.h"

// Takes a node from the pool (func_80027A24) and clears its state.
D_80077B14_Node* func_80027AD8(s32 arg0) {
    D_80077B14_Node* node = func_80027A24(arg0);

    if (node != NULL) {
        node->unkC.c.unk6 = 0x96;
        node->unkA = 0;
        node->unkB = 0;
        node->unk20 = 0;
        node->unk24 = 0;
        node->unk28 = 0;
        node->unk2C = 0;
        node->unk30 = 0;
        node->unk34 = 0;
        node->unk44 = 0;
        node->unkC.c.r = 0x80;
        node->unkC.c.g = 0x80;
        node->unkC.c.b = 0x80;
        node->unkC.c.step[0] = 0;
        node->unkC.c.step[1] = 0;
        node->unkC.c.step[2] = 0;
        node->unk38 = 0;
        node->unk3A = 0;
        node->unk3C = 0;
        node->unk3E = 0;
        node->unk40 = 0;
        node->unk42 = 0;
        node->unk4C = NULL;
    }
    return node;
}
