// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "rng.h"
#include "particle.h"

void func_8004DFDC(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    Particle* node;

    if ((RngNext() & 0xF) == 0) {
        vel[0] = ((RngNext() & 0x7F) - 0x40) << 12;
        vel[1] = -((RngNext() & 0x7F) + 0x80) << 12;
        vel[2] = ((RngNext() & 0x7F) - 0x40) << 12;
        node = ParticleSpawn(0xE, spot->pos, vel, 0x24);
        if (node != NULL) {
            node->color.c.life = 0x1E;
            node->color.c.r = 0x80;
            node->color.c.g = 0x80;
            node->color.c.b = 0xFF;
            node->color.c.step[0] = -8;
            node->color.c.step[1] = -8;
            node->color.c.step[2] = -0x10;
            node->accelY = 0x10000;
        }
    }
}
