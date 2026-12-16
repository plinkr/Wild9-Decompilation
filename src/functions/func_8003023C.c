// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8003023C(Particle* node) {
    if (node->color.c.life == 1) {
        func_800306DC(node->arg.ptr, NULL, &node->x, 0);
    }
}
