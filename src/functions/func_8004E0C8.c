// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "path.h"
#include "rng.h"
#include "particle.h"

void func_8004E0C8(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    s32 pos[3];
    PathState state;
    Particle* node;

    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    node = ParticleSpawn(0x12, spot->pos, vel, 0x24);
    if (node != NULL) {
        node->color.c.life = 4;
        node->color.c.r = 0x80;
        node->color.c.g = 0x80;
        node->color.c.b = 0x80;
        node->color.c.step[0] = -0x20;
        node->color.c.step[1] = -0x20;
        node->color.c.step[2] = -0x20;
    }
    PathStateCopy(&data->pathState, &state);
    PathMove(&state,
             (s16)D_8006FE08[data->props.facingAngle & 0xFFF] * data->unk160[0],
             0);
    pos[0] = state.pathX;
    pos[1] = state.groundY;
    pos[2] = state.pathZ;
    func_800510C8(&D_80073E30, spot->pos, pos);
    func_80051194(&D_80073E30, spot->pos, pos);
    func_800518B4(&D_80073E30, data);
    if ((RngNext() & 3) == 0) {
        node = ParticleSpawn(0x13, pos, vel, 0x24);
        if (node != NULL) {
            node->color.c.life = 0xF;
            node->scaleStep = 0x40;
            node->color.c.r = 0x80;
            node->color.c.g = 0x80;
            node->color.c.b = 0x80;
            node->color.c.step[0] = -8;
            node->color.c.step[1] = -8;
            node->color.c.step[2] = -8;
            node->rotY = state.angle + 0x400;
            node->sprite->flags |= SPRITE_ORIENTED;
            node->sprite->scale = RngRange(0x40, 0x200);
        }
    }
}
