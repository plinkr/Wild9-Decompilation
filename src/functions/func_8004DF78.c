// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "particle.h"

void func_8004DF78(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    Particle* node;

    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    node = ParticleSpawn(7, spot->pos, vel, 0x20);
    if (node != NULL) {
        node->color.c.r = 0x80;
        node->color.c.g = 0x40;
        node->color.c.b = 0x40;
        node->color.c.step[0] = -0x10;
        node->color.c.step[1] = -0x10;
        node->color.c.step[2] = -0x10;
    }
}
