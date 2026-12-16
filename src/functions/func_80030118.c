// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_80030118(Particle* node) {
    if (node->color.c.life == 1 && (node->color.word.word & 0xFFFFFF)) {
        node->color.c.life = 1000;
        node->velY = -node->velY / 2;
    }
}
