// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "frame.h"
#include "rng.h"
#include "collision_box.h"

void func_8002EC74(ScriptCtx* ctx) {
    s32 pos[3];
    s32 vel[3];
    KxpsBox rec;
    D_80077B14_Node* node;
    s32 sc1;
    s32 sc2;
    s32 pitch;
    s32 yaw;
    s32 speed;
    s32 value;
    s32 delta;
    s32 i;
    Entity* ent = ctx->unk44;
    EntityData* data = ent->data;

    pos[0] = ent->matrix.t[0];
    pos[1] = ent->matrix.t[1];
    pos[2] = ent->matrix.t[2];
    value = RngNext();
    pitch = data->props.rot[0].angle;
    speed = ctx->unk8[4] - 0x20;
    yaw = data->props.rot[1].angle;
    delta = -ctx->unk8[7];
    sc1 = D_8006FE08[pitch & 0xFFF];
    vel[1] = sc1 >> 16;
    vel[2] = (s16)sc1;
    sc2 = D_8006FE08[yaw & 0xFFF];
    vel[0] = (vel[2] * (sc2 >> 16)) >> 12;
    vel[2] = (vel[2] * (s16)sc2) >> 12;
    speed += value & 0x3F;
    vel[0] += (vel[0] * speed) >> 2;
    vel[1] += (vel[1] * speed) >> 2;
    vel[2] += (vel[2] * speed) >> 2;
    if (!(g_LogicFrameCount & 3)) {
        node = func_80027B64(0x3D, pos, vel, 0x24);
        if (node != NULL) {
            if (ctx->unk8[5] != 0) {
                node->unk4C = func_8002EB3C;
            }
            node->unkC.c.unk6 = 0x78;
            node->unk44 = 0x19;
            node->unkC.c.r = 0xC0;
            node->unkC.c.g = 0xC0;
            node->unkC.c.b = 0xC0;
            node->unkC.c.step[0] = delta;
            node->unkC.c.step[1] = delta;
            node->unkC.c.step[2] = delta * 2;
            node->unk30 = (node->unk24 >> 5) + (node->unk24 >> 3);
            node->unk42 = (RngNext() & 0x1F) + 0x14;
            if (g_LogicFrameCount & 4) {
                node->unk42 = -node->unk42;
            }
            node->sprite->unk4 = RngRange(0x33, 0x80);
        }
    }
    if (data->props.flags & 0x40) {
        rec.type = 1;
        rec.unk1 = 100;
        rec.halfX = 0xC0;
        rec.halfY = 0xC0;
        rec.halfZ = 0xC0;
        rec.centerX.half = 0;
        rec.centerY.half = 0;
        rec.centerZ.half = 0;
        for (i = 4; i != 0; i--) {
            CollisionBoxAdd(data, ent->matrix.t, &rec);
            rec.centerX.half += vel[0] >> 9;
            rec.centerY.half += vel[1] >> 9;
            rec.centerZ.half += vel[2] >> 9;
            rec.halfX += 0xC8;
            rec.halfY += 0xC8;
            rec.halfZ += 0xC8;
        }
    }
}
