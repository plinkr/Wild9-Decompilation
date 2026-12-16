// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "rng.h"
#include "sprite_table.h"

void func_80030160(Particle* node) {
    if (node->color.c.life == 1) {
        if ((node->sprite->sheet = g_SpriteTable[17].sheet) != NULL) {
            node->flags = 0;
            node->sprite->scale = 0x300;
            node->sprite->framePos = 0;
            node->sprite->frameStep = 0x100;
            node->velY = -node->velY / 2;
            node->rotZ = RngNext();
            node->color.c.life = 100;
            node->update = NULL;
        }
    }
}
