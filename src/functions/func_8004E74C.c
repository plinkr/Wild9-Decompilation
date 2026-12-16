// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "frame.h"
#include "rng.h"
#include "particle.h"

void func_8004E74C(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    Particle* node;

    if (!(g_LogicFrameCount & 1)) {
        vel[0] = ((RngNext() & 0xFF) - 0x80) << 12;
        vel[2] = ((RngNext() & 0xFF) - 0x80) << 12;
        vel[1] = -(RngNext() & 0x7F) << 12;
        node = ParticleSpawn(7, spot->pos, vel, 0x24);
        if (node != NULL) {
            node->color.c.life = 0x40;
            node->color.c.r = 0x60;
            node->color.c.g = 0x80;
            node->color.c.b = 0x60;
            node->color.c.step[0] = -8;
            node->color.c.step[1] = -8;
            node->color.c.step[2] = -8;
            node->accelY = 0x8000;
            node->sprite->scale = RngRange(0x100, 0x200);
        }
    }
}
