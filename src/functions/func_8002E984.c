// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8002E984(ScriptCtx* ctx) {
    s32 pos[3];
    s32 vel[3];
    D_80077B14_Node* node;
    s32 sc1;
    s32 sc2;
    s32 pitch;
    s32 yaw;
    s32 speed;
    s32 value;
    Entity* ent = ctx->unk44;
    EntityData* data = ent->data;

    pos[0] = ent->unk18.t[0];
    pos[1] = ent->unk18.t[1];
    pos[2] = ent->unk18.t[2];
    value = func_8001F7B4();
    pitch = data->unk190.unkBE[0].unk2;
    speed = ctx->unk8[4] - 0x20;
    yaw = data->unk190.unkBE[1].unk2;
    sc1 = D_8006FE08[pitch & 0xFFF];
    vel[1] = sc1 >> 16;
    vel[2] = (s16)sc1;
    sc2 = D_8006FE08[yaw & 0xFFF];
    vel[0] = (vel[2] * (sc2 >> 16)) >> 12;
    vel[2] = (vel[2] * (s16)sc2) >> 12;
    speed += value & 0x3F;
    vel[0] += vel[0] * speed;
    vel[1] += vel[1] * speed;
    vel[2] += vel[2] * speed;
    node = func_80027B64(0x1C, pos, vel, 0x24);
    if (node != NULL) {
        node->unkC.c.unk6 = 0x78;
        // !FAKE: `value` holds the colour, then the step, as the ROM's $v1
        // does; a separate local changes sched1's birthing priority.
        value = (func_8001F7B4() & 0x1F) + 0x60;
        node->unkC.c.r = value;
        node->unkC.c.g = value - 8;
        node->unkC.c.b = value - 0x10;
        value = func_8001F820(-12, -24);
        node->unkC.c.step[0] = value;
        node->unkC.c.step[1] = value;
        node->unkC.c.step[2] = value;
        node->sprite->unk4 = func_8001F820(0x180, 0x200);
    }
}
