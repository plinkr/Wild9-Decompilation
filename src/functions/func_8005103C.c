// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "rng.h"
#include "particle.h"

void func_8005103C(void* pos) {
    s32 vel[3];
    s32 vy;
    Particle* node;

    vy = -0x40000 - ((RngNext() & 0x7F) << 12);
    vel[0] = 0;
    vel[1] = vy;
    vel[2] = 0;
    node = ParticleSpawn(14, pos, vel, 0x24);
    if (node != NULL) {
        node->color.c.life = 30;
        node->accelY = 0x20000;
        node->color.c.r = 0x80;
        node->color.c.g = 0x80;
        node->color.c.b = 0x80;
        node->color.c.step[0] = -8;
        node->color.c.step[1] = -8;
        node->color.c.step[2] = -8;
    }
}
