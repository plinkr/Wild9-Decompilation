// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "particle.h"

void func_8003D634(Particle* node) {
    s32 vel[3];
    s32 pos[3];
    s32 floor;
    s32 depth;
    s32 dx;
    s32 z;

    if (node->sprite->scale == 0) {
        return;
    }
    floor = D_80077A44->unkEC << 12;
    if (node->y != floor) {
        node->velX = D_80077B88 << 9;
        node->velZ = -D_80077824 << 8;
        node->x += D_80077A44->unkE0 << 12;
        node->y += D_80077A44->unkE4 << 12;
        node->z += D_80077A44->unkE8 << 12;
        if (node->y >= floor) {
            ParticleFree(node);
            if (D_80077A44 != &D_8006F9A4) {
                return;
            }
            vel[0] = 0;
            vel[1] = 0;
            vel[2] = 0;
            pos[0] = node->x;
            pos[1] = 0xC8000;
            pos[2] = node->z;
            node = ParticleSpawn(9, pos, vel, 5);
            if (node == NULL) {
                return;
            }
            node->update = func_8003D634;
            node->color.c.r = 0x54;
            node->color.c.g = 0x54;
            node->color.c.b = 0x94;
            node->color.c.step[0] = -4;
            node->color.c.step[1] = -4;
            node->color.c.step[2] = -10;
            node->rotX = 0x400;
            node->rotY = -D_80077808;
            node->sprite->scale = 0x19;
            return;
        }
    } else {
        if (D_80077A94 != 0) {
            node->velX = 0;
            node->velZ = 0;
        } else {
            node->velX = D_80077B88 << 9;
            node->velZ = -D_80077824 << 11;
        }
        node->sprite->scale += 5;
    }
    z = (node->z >> 12) + 900;
    depth = z - D_80077C08[2];
    if (node->sprite == NULL) {
        return;
    }
    if (node->sprite->scale < 0x67 && depth >= 0) {
        dx = (node->x >> 12) - D_80077C08[0];
        dx = ABS(dx);
        if (depth >= dx) {
            return;
        }
    }
    ParticleFree(node);
}
