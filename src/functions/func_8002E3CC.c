// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8002E3CC(Particle* node) {
    node->sprite->scale += 0xC;
    if (node->sprite->scale > 0x180) {
        node->sprite->scale = 0x180;
    }
}
