// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "rng.h"
#include "particle.h"

void func_80031D04(ScriptCtx* ctx) {
    s32 vel[3];
    Particle* node;
    s32 i;
    Entity* ent = ctx->unk44;
    s32 count = ctx->unk8[4];
    s32 id = ctx->unk8[5];

    for (i = 0; i < count; i++) {
        vel[0] = RngRange(-50, 50) << 12;
        vel[1] = -(RngNext() & 0x7F000);
        vel[2] = RngRange(-50, 50) << 12;
        node = ParticleSpawn(id, ent->matrix.t, vel, 0x24);
        if (node != NULL) {
            node->delay = RngNext() & 3;
            node->color.c.life = 0x78;
            node->color.c.r = RngRange(0x6E, 0x8C);
            node->color.c.g = RngRange(0x6E, 0x8C);
            node->color.c.b = RngRange(0x6E, 0x8C);
            node->color.c.step[0] = -4;
            node->color.c.step[1] = -4;
            node->color.c.step[2] = -4;
            node->accelY = 0x4000;
            if (RngNext() & 1) {
                node->spinZ = 0x1C7;
            } else {
                node->spinZ = -0x1C7;
            }
            node->scaleStep = (RngNext() & 7) + 8;
            node->sprite->scale = 0x40;
        }
    }
}
