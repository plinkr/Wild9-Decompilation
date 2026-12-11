// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "rng.h"

void func_80045CF8(Entity* ent, s16 r, s16 g, s16 b) {
    s32 offset[3];
    s32 pos[3];
    D_80077B14_Node* node;
    s32 i;

    pos[0] = ent->matrix.t[0];
    pos[1] = ent->matrix.t[1];
    pos[2] = ent->matrix.t[2];
    for (i = 0; i < 6; i++) {
        offset[0] = RngRange(-50, 50) << 12;
        offset[1] = RngRange(-32, 32) << 12;
        offset[2] = RngRange(-50, 50) << 12;
        node = func_80027B64(0x11, pos, offset, 0);
        if (node != NULL) {
            node->unkC.c.r = r;
            node->unkC.c.g = g;
            node->unkC.c.b = b;
            node->unk30 = 0x4000;
            node->sprite->unk4 = RngRange(2, 0x4C);
        }
    }
}
