// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "rng.h"
#include "particle.h"

void func_80031F4C(ScriptCtx* ctx) {
    s32 pos[3];
    Entity* ent = ctx->unk44;
    Particle* node;

    pos[0] = ent->matrix.t[0] + ((RngBelow(400) - 200) << 12);
    pos[1] = ent->matrix.t[1];
    pos[2] = ent->matrix.t[2] + ((RngBelow(400) - 200) << 12);
    node = ParticleSpawn(0x45, pos, D_80077E90, 4);
    D_80077710 = node;
    if (node != NULL) {
        node->color.c.step[0] = -2;
        node->color.c.life = 0x40;
        D_80077710->color.c.step[1] = -2;
        D_80077710->color.c.step[2] = -2;
        D_80077710->rotX = -0x400;
        D_80077710->sprite->scale = (RngNext() & 0xFF) + 0x1CC;
    }
}
