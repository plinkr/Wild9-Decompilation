// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8002E0F4(ScriptCtx* ctx) {
    s32 pos[3];
    s32 vel[3];
    D_80077B14_Node* node;
    s32 value;
    s32 i;
    s32 count;
    s32 id;
    Entity* ent = ctx->unk44;

    if (func_8001F7B4() & 7) {
        return;
    }
    count = ctx->unk8[4];
    id = ctx->unk8[5];
    for (i = 0; i < count; i++) {
        pos[0] = ent->matrix.t[0] + (func_8001F820(-100, 100) << 12);
        pos[1] = ent->matrix.t[1] + (func_8001F820(-100, 100) << 12);
        pos[2] = ent->matrix.t[2] + (func_8001F820(-100, 100) << 12);
        vel[0] = func_8001F820(100, 150) << 12;
        vel[1] = func_8001F820(80, 120) << 12;
        vel[2] = func_8001F820(-5, 5) << 12;
        node = func_80027B64(id, pos, vel, 0x24);
        if (node != NULL) {
            node->unkC.c.unk6 = 0x78;
            node->unkC.c.r = func_8001F820(0x40, 0x80);
            node->unkC.c.g = func_8001F820(0x40, 0x80);
            node->unkC.c.b = func_8001F820(0x40, 0x80);
            value = func_8001F820(-3, -5);
            node->unkC.c.step[0] = value;
            node->unkC.c.step[1] = value;
            node->unkC.c.step[2] = value;
            node->unk2C = -vel[0] >> 5;
            node->unk30 = 0x20000;
            node->unk34 = -vel[0] >> 5;
            node->sprite->unk4 = func_8001F820(0x400, 0x500);
        }
    }
}
