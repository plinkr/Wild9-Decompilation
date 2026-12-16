// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "world.h"
#include "rng.h"
#include "particle.h"

void func_80052108(void) {
    s32 pos[3];
    s32 vel[3];
    Particle* node;

    if (g_PlayerEntity == NULL) {
        return;
    }
    pos[0] = g_PlayerEntity->matrix.t[0] + ((RngBelow(12000) - 6000) << 12);
    pos[1] = g_PlayerEntity->matrix.t[1] - (6000 << 12);
    pos[2] = g_PlayerEntity->matrix.t[2] + ((RngBelow(12000) - 6000) << 12);
    vel[0] = 0xF000;
    vel[1] = 0xE6000;
    vel[2] = 0;
    node = ParticleSpawn(0x1C, pos, vel, 4);
    if (node != NULL) {
        node->color.c.life = 0x20;
        node->color.c.r = 0x10;
        node->color.c.g = 0x30;
        node->color.c.b = 0;
        node->sprite->scale = 0x20;
    }
}
