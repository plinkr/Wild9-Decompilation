// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "rng.h"
#include "particle.h"

void func_8003DFE8(Entity* ent, s32* offset) {
    s32 vel[3];
    s32 pos[3];
    Particle* node;

    pos[0] = offset[0];
    pos[1] = offset[1] + (D_800777E8 >> 14);
    pos[2] = offset[2];
    VectorRotateZ(pos, -D_80077B88 - D_800777F0);
    VectorRotateY(pos, -D_80077BC8);
    pos[0] <<= 12;
    pos[1] <<= 12;
    pos[2] <<= 12;
    pos[0] += ent->matrix.t[0];
    pos[1] += ent->matrix.t[1];
    pos[2] += ent->matrix.t[2];
    vel[0] = pos[0] >> 4;
    vel[1] = 0;
    vel[2] = -D_80077824 << 8;
    node = ParticleSpawn(7, pos, vel, 0x60);
    if (node != NULL) {
        node->sprite->scale = 0x26;
        node->scaleStep = -2;
        node->color.c.r = 0x80;
        node->color.c.g = 0x80;
        node->color.c.b = 0xFF;
        node->color.c.step[0] = RngRange(-0x18, -0x10);
        node->color.c.step[1] = RngRange(-0x20, -0x18);
        node->color.c.step[2] = RngRange(-4, -2);
        node->rotY = -D_80077BC8;
    }
    if (D_80077A44->unk40 == 0 && D_80077A44->unk3C == 1) {
        pos[1] = 0xE0000 - ent->matrix.t[1];
        node = ParticleSpawn(7, pos, vel, 0x20);
        if (node != NULL) {
            node->sprite->scale = 0x26;
            node->scaleStep = -2;
            node->color.c.r = 0x20;
            node->color.c.g = 0x20;
            node->color.c.b = 0x40;
            node->color.c.step[0] = RngRange(-0x18, -0x10);
            node->color.c.step[1] = RngRange(-0x20, -0x18);
            node->color.c.step[2] = RngRange(-4, -2);
            node->rotY = -D_80077BC8;
        }
    }
}
