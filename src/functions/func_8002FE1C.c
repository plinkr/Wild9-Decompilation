// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "frame.h"
#include "rng.h"
#include "sprite_table.h"

void func_8002FE1C(Particle* node) {
    if (!(g_LogicFrameCount & 0xF)) {
        node->accelX = (RngNext() & 1) ? -0x2000 : 0x2000;
        node->accelZ = (RngNext() & 1) ? -0x2000 : 0x2000;
    }
    if (node->velX > 0x19000 && node->accelX > 0) {
        node->accelX = -0x2000;
    }
    if (node->velX < -0x19000 && node->accelX < 0) {
        node->accelX = 0x2000;
    }
    if (node->velZ > 0x19000 && node->accelZ > 0) {
        node->accelZ = -0x2000;
    }
    if (node->velZ < -0x19000 && node->accelZ < 0) {
        node->accelZ = 0x2000;
    }
    if (node->color.c.life == 1) {
        if ((node->sprite->sheet = g_SpriteTable[17].sheet) != NULL) {
            node->flags = 0;
            node->sprite->scale = 0x100;
            node->sprite->framePos = 0;
            node->sprite->frameStep = 0x200;
            node->color.c.r = 0x30;
            node->color.c.g = 0x30;
            node->color.c.b = 0x40;
            node->color.c.life = 100;
            node->update = NULL;
        }
    }
}
