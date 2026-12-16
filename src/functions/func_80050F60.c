// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "camera.h"
#include "rng.h"
#include "particle.h"

void func_80050F60(void* pos, s32 speed, s32 value) {
    s32 vel[3];
    Particle* node;

    vel[0] = speed;
    vel[1] = 0;
    vel[2] = 0;
    VectorRotateZ(vel, RngBelow(0x1000));
    VectorRotateX(vel, RngBelow(0x1000));
    vel[0] <<= 12;
    vel[1] <<= 12;
    vel[2] <<= 12;
    node = ParticleSpawn(9, pos, vel, 100);
    if (node != NULL) {
        node->color.c.life = 60;
        node->color.c.step[0] = -8;
        node->color.c.step[1] = -4;
        node->color.c.step[2] = -8;
        node->spinZ = -40;
        node->scaleStep = -5;
        node->sprite->scale = value;
    }
}
