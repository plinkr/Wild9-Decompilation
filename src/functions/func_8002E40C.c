// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "particle.h"

void func_8002E40C(ScriptCtx* ctx) {
    s32 pos[3];
    s32 vel[3];
    Particle* node;
    Entity* ent = ctx->unk44;
    EntityData* data = ent->data;

    pos[0] = ent->matrix.t[0];
    pos[1] = ent->matrix.t[1];
    pos[2] = ent->matrix.t[2];
    vel[0] = func_80024300(ent->matrix.m[0][2], -0xC8000, 12);
    vel[1] = func_80024300(ent->matrix.m[1][2], -0xC8000, 12);
    vel[2] = func_80024300(ent->matrix.m[2][2], -0xC8000, 12);
    node = ParticleSpawn(0xF, pos, vel, 0x24);
    if (node != NULL) {
        node->color.c.r = 0x40;
        node->color.c.g = 0x80;
        node->color.c.b = 0x80;
        node->color.c.step[0] = -2;
        node->color.c.step[1] = -4;
        node->color.c.step[2] = -8;
        node->update = func_8002E3CC;
        node->color.c.life = 0x20;
        node->sprite->flags |= SPRITE_ORIENTED;
        node->sprite->scale = 0x26;
        node->rotY = data->pathState.angle - 0x400;
        node->spinX = 0x71;
        node->spinY = 0xAA;
    }
}
