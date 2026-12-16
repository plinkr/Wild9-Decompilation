// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8002EB10(Particle* node) {
    if (node->color.c.r >= 0xE0) {
        node->color.c.step[0] = -0x10;
        node->color.c.step[1] = -0x10;
        node->color.c.step[2] = -0x10;
        node->update = NULL;
    }
}
