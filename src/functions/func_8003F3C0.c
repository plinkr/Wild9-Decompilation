// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "rng.h"
#include "particle.h"

void func_8003F3C0(Entity* ent, s32 arg1) {
    s32 pos[3];
    s32 vel[3];
    Particle* node;
    s32 shade;

    if (D_80077838 & 1) {
        return;
    }
    if (arg1 >= 31) {
        pos[0] = ent->matrix.t[0];
        pos[1] = ent->matrix.t[1];
        pos[2] = ent->matrix.t[2];
        vel[0] = RngRange(-1, 1) << 12;
        vel[1] = RngRange(-1, 1) << 12;
        vel[2] = RngRange(-20, -50) << 12;
        node = ParticleSpawn(1, pos, vel, 0);
        if (node == NULL) {
            return;
        }
        shade = RngRange(0x40, 0x80);
        node->color.c.r = shade;
        node->color.c.g = shade;
        node->color.c.b = shade;
        node->color.c.step[0] = -3;
        node->color.c.step[1] = -3;
        node->color.c.step[2] = -3;
        node->sprite->scale = RngRange(0x1E, 0x3C);
    } else {
        pos[0] = ent->matrix.t[0];
        pos[1] = ent->matrix.t[1];
        pos[2] = ent->matrix.t[2];
        vel[0] = RngRange(-1, 1) << 12;
        vel[1] = RngRange(-1, 1) << 12;
        vel[2] = RngRange(-20, -50) << 12;
        node = ParticleSpawn(7, pos, vel, 0);
        if (node == NULL) {
            return;
        }
        node->color.c.r = 0x70;
        node->color.c.g = 0x70;
        node->color.c.b = 0x70;
        node->color.c.step[0] = -3;
        node->color.c.step[1] = -3;
        node->color.c.step[2] = -3;
        node->scaleStep = -5;
        node->sprite->scale = RngRange(0x1E, 0x3C);
    }
}
