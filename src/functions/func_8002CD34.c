// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_8002CD34(ScriptCtx* ctx) {
    s32 offset[3];
    VECTOR delta;
    Entity* ent = ctx->unk44;
    EntityData* data = ent->data;
    D_80077B14_Node* node;
    s32 value;
    s32 count;
    s32 type;
    s32 i;

    if (D_800777E0 == NULL) {
        value = 0x100;
    } else {
        delta.vx = (D_800777E0->unk2CC.unk20 - data->unk2CC.unk20) >> 12;
        delta.vy = (D_800777E0->unk2CC.unk24 - data->unk2CC.unk24) >> 12;
        delta.vz = (D_800777E0->unk2CC.unk28 - data->unk2CC.unk28) >> 12;
        value = func_80027CA8(&delta);
        if (value < 1000) {
            value = 0x100;
        }
        if (value > 9000) {
            value = 0;
        } else {
            value = ((10000 - value) << 8) / 8000;
        }
    }
    value = value * data->unk190.unk34 / 333;
    if (value > 10) {
        if (value > 255) {
            value = 255;
        }
        func_8001DA34(0, 12, value);
        if (value > 200) {
            value = 200;
        }
        func_8001DA70(0, 20, value);
    }
    count = ctx->unk8[4];
    type = ctx->unk8[5];
    for (i = 0; i < count; i++) {
        offset[0] = func_8001F820(-100, 100) << 12;
        offset[1] = (func_8001F7B4() & 0x7F000) - 0x40000;
        offset[2] = func_8001F820(-100, 100) << 12;
        node = func_80027B64(type, ent->unk18.t, offset, 0);
        if (node != NULL) {
            node->unkB = func_8001F7B4() & 3;
            node->unkC.c.r = func_8001F820(0x40, 0x80);
            node->unkC.c.g = func_8001F820(0x40, 0x80);
            node->unkC.c.b = func_8001F820(0x40, 0x80);
            if (type == 0x11) {
                node->unkC.c.b = node->unkC.c.r = node->unkC.c.g >> 2;
            }
            node->unkC.c.step[0] = 0;
            node->unkC.c.step[1] = 0;
            node->unkC.c.step[2] = 0;
            node->unk30 = 0x4000;
            node->unk3C = func_8001F7B4();
            node->sprite->unk4 = func_8001F820(0x200, 0x280);
        }
    }
}
