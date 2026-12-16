// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "rng.h"
#include "sprite_table.h"

void func_8002FFD4(Particle* node) {
    if (node->color.c.life == 1) {
        if ((node->sprite->sheet = g_SpriteTable[53].sheet) != NULL) {
            node->flags = 0;
            node->sprite->scale = 0x100;
            node->sprite->framePos = 0;
            node->sprite->frameStep = 0x100;
            node->color.c.r = 0x20;
            node->color.c.g = 0x20;
            node->color.c.b = 0;
            node->velX = 0;
            node->velY = 0;
            node->velZ = 0;
            node->accelX = 0;
            node->accelY = 0;
            node->accelZ = 0;
            node->rotZ = RngNext();
            node->color.c.life = 100;
            node->update = NULL;
        }
    }
}
