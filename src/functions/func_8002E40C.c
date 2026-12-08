// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8002E40C(ScriptCtx* ctx) {
    s32 pos[3];
    s32 vel[3];
    D_80077B14_Node* node;
    Entity* ent = ctx->unk44;
    EntityData* data = ent->data;

    pos[0] = ent->matrix.t[0];
    pos[1] = ent->matrix.t[1];
    pos[2] = ent->matrix.t[2];
    vel[0] = func_80024300(ent->matrix.m[0][2], -0xC8000, 12);
    vel[1] = func_80024300(ent->matrix.m[1][2], -0xC8000, 12);
    vel[2] = func_80024300(ent->matrix.m[2][2], -0xC8000, 12);
    node = func_80027B64(0xF, pos, vel, 0x24);
    if (node != NULL) {
        node->unkC.c.r = 0x40;
        node->unkC.c.g = 0x80;
        node->unkC.c.b = 0x80;
        node->unkC.c.step[0] = -2;
        node->unkC.c.step[1] = -4;
        node->unkC.c.step[2] = -8;
        node->unk4C = func_8002E3CC;
        node->unkC.c.unk6 = 0x20;
        node->sprite->unkC |= 8;
        node->sprite->unk4 = 0x26;
        node->unk3A = data->pathState.angle - 0x400;
        node->unk3E = 0x71;
        node->unk40 = 0xAA;
    }
}
