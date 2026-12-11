// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "rng.h"

void func_80031F4C(ScriptCtx* ctx) {
    s32 pos[3];
    Entity* ent = ctx->unk44;
    D_80077B14_Node* node;

    pos[0] = ent->matrix.t[0] + ((RngBelow(400) - 200) << 12);
    pos[1] = ent->matrix.t[1];
    pos[2] = ent->matrix.t[2] + ((RngBelow(400) - 200) << 12);
    node = func_80027B64(0x45, pos, D_80077E90, 4);
    D_80077710 = node;
    if (node != NULL) {
        node->unkC.c.step[0] = -2;
        node->unkC.c.unk6 = 0x40;
        D_80077710->unkC.c.step[1] = -2;
        D_80077710->unkC.c.step[2] = -2;
        D_80077710->unk38 = -0x400;
        D_80077710->sprite->unk4 = (RngNext() & 0xFF) + 0x1CC;
    }
}
