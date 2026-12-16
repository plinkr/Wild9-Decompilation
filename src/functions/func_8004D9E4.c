// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "rng.h"
#include "particle.h"

void func_8004D9E4(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    Particle* node;

    if ((RngNext() & 3) == 0) {
        vel[0] = 0;
        vel[1] = 0;
        vel[2] = 0;
        node = ParticleSpawn(3, spot->pos, vel, 0);
        if (node != NULL) {
            node->accelY = 0x4000;
            node->accelX = -(RngRange(0, 8) << 12);
        }
    }
}
