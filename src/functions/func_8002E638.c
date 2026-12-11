// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "rng.h"

void func_8002E638(ScriptCtx* ctx) {
    s32 pos[3];
    s32 vel[3];
    D_80077B14_Node* node;
    s32 i;
    s32 count = ctx->unk8[4];
    s32 id = ctx->unk8[5];
    s32 value = ctx->unk8[6];
    EntityData* data = ctx->unk44->data;
    Entity* other = data->contact;

    pos[0] = other->matrix.t[0];
    pos[1] = other->matrix.t[1];
    pos[2] = other->matrix.t[2];
    for (i = 0; i < count; i++) {
        vel[0] = RngRange(-value, value) << 12;
        vel[1] = -RngBelow(value) << 12;
        vel[2] = RngRange(-value, value) << 12;
        node = func_80027B64(id, pos, vel, 0);
        if (node == NULL) {
            return;
        }
        if (id == 0x11) {
            node->unkC.c.r = 0x20;
            node->unkC.c.b = 0x20;
        }
        node->unk30 = 0x8000;
        node->sprite->unk4 = 0x200;
    }
}
