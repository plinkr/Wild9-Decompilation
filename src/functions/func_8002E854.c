// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "frame.h"

void func_8002E854(ScriptCtx* ctx) {
    s32 pos[3];
    s32 vel[3];
    D_80077B14_Node* node;
    Entity* ent;
    s32 value = func_8001F7B4() & 0xFF;
    s32 slot6 = ctx->unk8[6];
    s32 slot4 = ctx->unk8[4];
    s32 slot5 = ctx->unk8[5];

    if (!(g_LogicFrameCount & 0x1F) || value < slot5) {
        ent = ctx->unk44;
        pos[0] = ent->matrix.t[0] + (func_8001F820(-slot4, slot4) << 12);
        pos[1] = ent->matrix.t[1];
        pos[2] = ent->matrix.t[2] + (func_8001F820(-slot4, slot4) << 12);
        vel[0] = 0;
        vel[1] = -0xC8000 - (func_8001F7EC(100) << 12);
        if (slot6 < 0) {
            vel[1] = -vel[1];
            slot6 = -slot6;
        }
        vel[2] = 0;
        node = func_80027B64(0x52, pos, vel, 4);
        if (node != NULL) {
            node->unkC.c.unk6 = slot6;
            node->sprite->unk4 = (func_8001F7B4() & 0x3F) + 0x20;
            node->unkC.c.r = 0x40;
            node->unkC.c.g = 0x40;
            node->unkC.c.b = 0x37;
        }
    }
}
