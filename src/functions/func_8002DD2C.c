// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_8002DD2C(ScriptCtx* ctx) {
    s32 offset[3];
    s32 angle = 0;
    Entity* ent = ctx->unk44;
    s32 count = ctx->unk8[4];
    s32 type = ctx->unk8[5];
    s32 step;
    D_80077B14_Node* node;
    s32 i;

    offset[1] = -0x140000;
    offset[0] = 0;
    offset[2] = 0;
    step = 0x1000 / count;
    node = func_80027B64(type, ent->matrix.t, offset, 0);
    if (node != NULL) {
        node->unkC.c.r = func_8001F820(0x5A, 0x80);
        node->unkC.c.g = func_8001F820(0x5A, 0x80);
        node->unkC.c.b = func_8001F820(0x5A, 0x80);
        node->unk30 = 0xF000;
        node->sprite->unk4 = func_8001F820(0x380, 0x480);
    }
    for (i = 0; i < count; i++, angle += step) {
        offset[0] = (D_8006FE08[angle & 0xFFF] >> 16) * 100;
        offset[1] = -0xC8000 - (func_8001F820(0x50, 0x78) << 12);
        offset[2] = (s16)D_8006FE08[angle & 0xFFF] * 100;
        node = func_80027B64(type, ent->matrix.t, offset, 0);
        if (node != NULL) {
            node->unkC.c.r = func_8001F820(0x40, 0x80);
            node->unkC.c.g = func_8001F820(0x40, 0x80);
            node->unkC.c.b = func_8001F820(0x40, 0x80);
            node->unk30 = 0x10000;
            node->sprite->unk4 = func_8001F820(0x300, 0x400);
        }
        offset[0] = (D_8006FE08[angle & 0xFFF] >> 16) * 25;
        offset[1] = (func_8001F7B4() & 0x7FFF) - 0x64000;
        offset[2] = (s16)D_8006FE08[angle & 0xFFF] * 25;
        node = func_80027B64(type, ent->matrix.t, offset, 0);
        if (node != NULL) {
            node->unkC.c.r = func_8001F820(0x40, 0x80);
            node->unkC.c.g = func_8001F820(0x40, 0x80);
            node->unkC.c.b = func_8001F820(0x40, 0x80);
            node->sprite->unk4 = func_8001F820(0x300, 0x400);
        }
        offset[0] = (D_8006FE08[angle & 0xFFF] >> 16) * 50;
        offset[1] = -0x19000;
        offset[2] = (s16)D_8006FE08[angle & 0xFFF] * 50;
        node = func_80027B64(type, ent->matrix.t, offset, 0);
        if (node != NULL) {
            node->unkC.c.r = func_8001F820(0x40, 0x80);
            node->unkC.c.g = func_8001F820(0x40, 0x80);
            node->unkC.c.b = func_8001F820(0x40, 0x80);
            node->sprite->unk4 = func_8001F820(0x300, 0x400);
        }
    }
}
