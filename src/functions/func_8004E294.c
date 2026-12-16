// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "camera.h"
#include "frame.h"
#include "rng.h"
#include "particle.h"

void func_8004E294(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    Particle* node;

    if (!(g_LogicFrameCount & 1)) {
        vel[0] = ((RngNext() & 0xF) - 8) << 12;
        vel[1] = ((RngNext() & 0xF) + 0x10) << 12;
        vel[2] = (((RngNext() & 0xF) - 8) << 12) + 0x18000;
        VectorRotateY(vel, data->pathState.angle);
        node = ParticleSpawn(7, spot->pos, vel, 0x24);
        if (node != NULL) {
            node->color.c.life = 0x40;
            node->color.c.r = 0x20;
            node->color.c.g = 0x30;
            node->color.c.b = 0x20;
            node->color.c.step[0] = -1;
            node->color.c.step[1] = -1;
            node->color.c.step[2] = -1;
            node->sprite->scale = RngRange(0x100, 0x200);
        }
    }
}
