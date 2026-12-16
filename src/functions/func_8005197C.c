// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "rng.h"
#include "particle.h"

void func_8005197C(void* pos, s32 value) {
    s32 vel[3];
    Particle* node;
    s32 rnd;

    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    node = ParticleSpawn(7, pos, vel, 0x20);
    if (node != NULL) {
        rnd = RngNext() & 0x1F;
        node->color.c.r = 0x80 - rnd;
        node->color.c.g = 0x70 - rnd;
        node->color.c.b = 0x60 - rnd;
        rnd = RngRange(-16, -12);
        node->color.c.step[0] = rnd;
        node->color.c.step[1] = rnd;
        node->color.c.step[2] = rnd;
        node->sprite->scale = value;
    }
}
