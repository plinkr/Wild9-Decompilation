// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "gte.h"
#include "types.h"
#include "frame.h"
#include "rng.h"
#include "particle.h"

void func_8004E5D0(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    SVECTOR dir;
    s32 angle;
    Particle* node;

    if (!(g_LogicFrameCount & 1)) {
        angle = RngRange(-0xC0, 0xC0) + 0x100;
        dir.vx = 0;
        dir.vy = (D_8006FE08_HI(angle & 0xFFF) * 75) >> 11;
        dir.vz = (-((s16)D_8006FE08[angle & 0xFFF] * 150) >> 12) +
                 (RngNext() & 0x1F);
        gte_SetRotMatrix(&ent->matrix);
        gte_ldv0(&dir);
        gte_rtv0();
        gte_stlvnl(vel);
        vel[0] <<= 11;
        vel[1] <<= 11;
        vel[2] <<= 11;
        node = ParticleSpawn(0x35, spot->pos, vel, 0);
        if (node != NULL) {
            node->color.c.life = 0x1E;
            node->color.c.b = 0;
            node->sprite->scale = RngRange(0x166, 0x200);
        }
    }
}
