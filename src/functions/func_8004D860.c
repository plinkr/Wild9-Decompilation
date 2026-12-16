// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "rng.h"
#include "particle.h"

void func_8004D860(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    Particle* node;

    if ((RngNext() & 0xFF) < 0x40) {
        vel[0] = 0;
        vel[1] = -0x20000 - (RngNext() & 0x20000);
        vel[2] = 0;
        node = ParticleSpawn(3, spot->pos, vel, 0);
        if (node != NULL) {
            node->color.c.step[0] = -8;
            node->color.c.step[1] = -8;
            node->color.c.step[2] = -8;
            node->accelX = -(RngRange(0, 8) << 12);
        }
    }
}
