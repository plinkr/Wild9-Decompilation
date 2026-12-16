// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "rng.h"
#include "particle.h"

void func_80045A68(Entity* ent, D_8007C828_Type* data) {
    s32 offset[3];
    s32 pos[3];
    Particle* node;
    s32 i;

    pos[0] = ent->matrix.t[0];
    pos[2] = ent->matrix.t[2];
    offset[2] = 0;
    for (i = 0; i < 15; i++) {
        offset[0] = (RngRange(-100, 100) - data->unk0) << 7;
        offset[1] = (RngRange(-100, 0) - data->unk4) << 7;
        pos[0] = ent->matrix.t[0] + (((RngNext() & 0xFF) - 0x80) << 12);
        pos[1] = ent->matrix.t[1] + (((RngNext() & 0xFF) - 0x80) << 12);
        node = ParticleSpawn(1, pos, offset, 0);
        if (node != NULL) {
            node->color.c.step[0] = -5;
            node->color.c.step[1] = -5;
            node->color.c.step[2] = -5;
            node->accelY = 0x4000;
            node->sprite->scale = RngRange(5, 20);
        }
    }
}
