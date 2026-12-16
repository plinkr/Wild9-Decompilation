// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// Rotates the node's colour bytes and their steps one place down and returns
// the old red. The return is what keeps red in $v0: local-alloc gives a value
// copied to a hard register that register before it ranks the other bytes.
s32 func_8002FFA0(Particle* node) {
    s32 t;
    s8 s;

    t = node->color.c.r;
    node->color.c.r = node->color.c.g;
    node->color.c.g = node->color.c.b;
    node->color.c.b = t;
    s = node->color.c.step[0];
    node->color.c.step[0] = node->color.c.step[1];
    node->color.c.step[1] = node->color.c.step[2];
    node->color.c.step[2] = s;
    return t;
}
