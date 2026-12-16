// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "rng.h"
#include "particle.h"

void func_8002E984(ScriptCtx* ctx) {
    s32 pos[3];
    s32 vel[3];
    Particle* node;
    s32 sc1;
    s32 sc2;
    s32 pitch;
    s32 yaw;
    s32 speed;
    s32 value;
    Entity* ent = ctx->unk44;
    EntityData* data = ent->data;

    pos[0] = ent->matrix.t[0];
    pos[1] = ent->matrix.t[1];
    pos[2] = ent->matrix.t[2];
    value = RngNext();
    pitch = data->props.rot[0].angle;
    speed = ctx->unk8[4] - 0x20;
    yaw = data->props.rot[1].angle;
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
    node = ParticleSpawn(0x1C, pos, vel, 0x24);
    if (node != NULL) {
        node->color.c.life = 0x78;
        // `value` is reused for the step, as in func_8002E0F4: a separate
        // local changes sched1's birth order.
        value = (RngNext() & 0x1F) + 0x60;
        node->color.c.r = value;
        node->color.c.g = value - 8;
        node->color.c.b = value - 0x10;
        value = RngRange(-12, -24);
        node->color.c.step[0] = value;
        node->color.c.step[1] = value;
        node->color.c.step[2] = value;
        node->sprite->scale = RngRange(0x180, 0x200);
    }
}
