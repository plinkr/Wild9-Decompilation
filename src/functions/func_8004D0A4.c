// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "particle.h"

void func_8004D0A4(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];

    vel[2] = 0;
    vel[1] = 0;
    vel[0] = 0;
    ParticleSpawn(1, spot->pos, vel, data->props.facing == -1);
}
