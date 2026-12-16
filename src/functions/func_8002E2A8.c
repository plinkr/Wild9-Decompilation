// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "particle.h"

void func_8002E2A8(ScriptCtx* ctx) {
    s32 pos[3];
    s32 vel[3];
    Particle* node;
    Entity* ent;
    s32 delta = func_8003BF08();
    s32 value0 = func_8003BE8C();
    u32 value1 = (func_8003BE8C() << 8) / 100U;
    u32 value2 = (func_8003BE8C() << 8) / 100U;

    ent = ctx->unk44;
    pos[0] = ent->matrix.t[0];
    pos[1] = ent->matrix.t[1];
    pos[2] = ent->matrix.t[2];
    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    node = ParticleSpawn(0xF, pos, vel, 0x24);
    if (node != NULL) {
        node->scaleStep = value2;
        node->color.c.r = 0x30;
        node->color.c.g = 0x30;
        node->color.c.b = 0x40;
        node->color.c.step[0] = delta * 3 / 8;
        node->color.c.step[1] = delta * 3 / 8;
        node->color.c.step[2] = delta / 2;
        node->color.c.life = value0 * 2;
        node->sprite->scale = value1;
        node->rotX = 0x400;
    }
}
