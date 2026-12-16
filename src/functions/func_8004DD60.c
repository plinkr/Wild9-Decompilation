// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "rng.h"
#include "particle.h"

void func_8004DD60(Entity* ent, EntityData* data, EntityPoint* spot) {
    // Locals: the ROM keeps both constants in saved registers across the loop.
    s32 count = 12;
    s32 type = 1;
    s32 vel[3];
    Particle* node;
    s32 i;

    for (i = 0; i < count; i++) {
        vel[0] = RngRange(-0x64, 0x64) << 12;
        vel[1] = (RngNext() & 0x7F000) - 0x40000;
        vel[2] = RngRange(-0x64, 0x64) << 12;
        node = ParticleSpawn(type, ent->matrix.t, vel, 0);
        if (node != NULL) {
            node->color.c.r = RngRange(0x40, 0x80);
            node->color.c.g = RngRange(0x40, 0x80);
            node->color.c.b = RngRange(0x40, 0x80);
            node->color.c.step[0] = 0;
            node->color.c.step[1] = 0;
            node->color.c.step[2] = 0;
            node->accelY = 0x4000;
            node->sprite->scale = RngRange(0x200, 0x280);
        }
    }
}
