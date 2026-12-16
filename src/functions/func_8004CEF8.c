// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "rng.h"
#include "particle.h"

void func_8004CEF8(func_8004C8F0_Obj* trail, s32 type, s32 range, s32* from) {
    s32 pos[3];
    s32 offset[3];
    func_8004C8F0_Point* point;
    Particle* node;

    if (trail->unk1 > 0) {
        if (from != NULL) {
            pos[0] = from[0];
            pos[1] = from[1];
            pos[2] = from[2];
        } else {
            point = &trail->unk1C[trail->unk0 & 0x1F];
            pos[0] = point->unk4[0];
            pos[1] = point->unk4[1];
            pos[2] = point->unk4[2];
        }
        if (range != 0) {
            offset[0] = RngRange(-range, range) << 12;
            offset[1] = RngRange(-range, range) << 12;
            offset[2] = RngRange(-range, range) << 12;
        } else {
            offset[0] = 0;
            offset[1] = 0;
            offset[2] = 0;
        }
        node = ParticleSpawn(type, pos, offset, 0);
        if (node != NULL) {
            node->color.c.life = 0x20;
            if (type == 6) {
                node->color.c.r = 0x40;
                node->color.c.g = 0x40;
                node->color.c.b = 0x80;
                node->color.c.step[0] = -2;
                node->color.c.step[1] = -2;
                node->color.c.step[2] = -4;
            } else {
                node->color.c.r = 0x80;
                node->color.c.g = 0x80;
                node->color.c.b = 0x80;
                node->color.c.step[0] = -4;
                node->color.c.step[1] = -4;
                node->color.c.step[2] = -4;
            }
            node->accelX = -node->velX >> 4;
            node->accelY = 0x8000 - (node->velY >> 4);
            node->accelZ = -node->velZ >> 4;
        }
    }
}
