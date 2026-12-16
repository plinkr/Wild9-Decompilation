// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "rng.h"
#include "particle.h"

void func_8004D8F8(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    Particle* node;

    if ((RngNext() & 0xFF) < 0x80) {
        vel[0] = 0;
        vel[1] = (RngNext() & 0x7F000) - 0xC0000;
        vel[2] = 0;
        node = ParticleSpawn(1, spot->pos, vel, 0);
        if (node != NULL) {
            node->accelY = 0x4000;
            node->color.c.r = -0x80 - (RngNext() & 0x1F);
            node->color.c.g = -0x80 - (RngNext() & 0x1F);
            node->color.c.b = -0x80 - (RngNext() & 0x1F);
            node->color.c.step[0] = -(RngNext() & 7);
            node->color.c.step[1] = -8 - (RngNext() & 7);
            node->color.c.step[2] = -(RngNext() & 7);
        }
    }
}
