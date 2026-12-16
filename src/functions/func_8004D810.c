// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "rng.h"
#include "particle.h"

void func_8004D810(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];

    if ((RngNext() & 0xFF) < 0x20) {
        vel[2] = 0;
        vel[1] = 0;
        vel[0] = 0;
        ParticleSpawn(4, spot->pos, vel, 0);
    }
}
