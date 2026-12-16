// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "rng.h"
#include "particle.h"

void func_8002E0F4(ScriptCtx* ctx) {
    s32 pos[3];
    s32 vel[3];
    Particle* node;
    s32 value;
    s32 i;
    s32 count;
    s32 id;
    Entity* ent = ctx->unk44;

    if (RngNext() & 7) {
        return;
    }
    count = ctx->unk8[4];
    id = ctx->unk8[5];
    for (i = 0; i < count; i++) {
        pos[0] = ent->matrix.t[0] + (RngRange(-100, 100) << 12);
        pos[1] = ent->matrix.t[1] + (RngRange(-100, 100) << 12);
        pos[2] = ent->matrix.t[2] + (RngRange(-100, 100) << 12);
        vel[0] = RngRange(100, 150) << 12;
        vel[1] = RngRange(80, 120) << 12;
        vel[2] = RngRange(-5, 5) << 12;
        node = ParticleSpawn(id, pos, vel, 0x24);
        if (node != NULL) {
            node->color.c.life = 0x78;
            node->color.c.r = RngRange(0x40, 0x80);
            node->color.c.g = RngRange(0x40, 0x80);
            node->color.c.b = RngRange(0x40, 0x80);
            value = RngRange(-3, -5);
            node->color.c.step[0] = value;
            node->color.c.step[1] = value;
            node->color.c.step[2] = value;
            node->accelX = -vel[0] >> 5;
            node->accelY = 0x20000;
            node->accelZ = -vel[0] >> 5;
            node->sprite->scale = RngRange(0x400, 0x500);
        }
    }
}
