// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_80031D04(ScriptCtx* ctx) {
    s32 vel[3];
    D_80077B14_Node* node;
    s32 i;
    Entity* ent = ctx->unk44;
    s32 count = ctx->unk8[4];
    s32 id = ctx->unk8[5];

    for (i = 0; i < count; i++) {
        vel[0] = func_8001F820(-50, 50) << 12;
        vel[1] = -(func_8001F7B4() & 0x7F000);
        vel[2] = func_8001F820(-50, 50) << 12;
        node = func_80027B64(id, ent->matrix.t, vel, 0x24);
        if (node != NULL) {
            node->unkB = func_8001F7B4() & 3;
            node->unkC.c.unk6 = 0x78;
            node->unkC.c.r = func_8001F820(0x6E, 0x8C);
            node->unkC.c.g = func_8001F820(0x6E, 0x8C);
            node->unkC.c.b = func_8001F820(0x6E, 0x8C);
            node->unkC.c.step[0] = -4;
            node->unkC.c.step[1] = -4;
            node->unkC.c.step[2] = -4;
            node->unk30 = 0x4000;
            if (func_8001F7B4() & 1) {
                node->unk42 = 0x1C7;
            } else {
                node->unk42 = -0x1C7;
            }
            node->unk44 = (func_8001F7B4() & 7) + 8;
            node->sprite->unk4 = 0x40;
        }
    }
}
