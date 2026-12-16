// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "rng.h"
#include "sprite_table.h"

void func_8002EB3C(Particle* node) {
    s32 value;

    if (node->color.c.r <= 0x14) {
        if ((node->sprite->sheet = g_SpriteTable[63].sheet) == NULL) {
            node->color.c.life = 1;
        } else {
            node->sprite->frameStep = 0;
            node->color.c.life = 0x1E;
            node->color.c.r = 0x40;
            node->color.c.g = 0x40;
            node->color.c.b = 0x40;
            node->color.c.step[0] = 0x18;
            node->color.c.step[1] = 0x18;
            node->color.c.step[2] = 0x18;
            value = RngNext();
            if (value & 0x100) {
                value = (value & 0x3F) + 0x10;
            } else {
                value = -(value & 0x3F) - 0x10;
            }
            node->accelX = value << 7;
            node->velX -= value << 12;
            value = RngNext();
            if (value & 0x100) {
                value = (value & 0x3F) + 0x10;
            } else {
                value = -(value & 0x3F) - 0x10;
            }
            node->accelZ = value << 7;
            node->velZ -= value << 12;
            node->y -= node->velY;
            node->velY >>= 1;
            node->accelY = -node->velY >> 5;
        }
        node->update = func_8002EB10;
        node->scaleStep = 0;
    }
}
