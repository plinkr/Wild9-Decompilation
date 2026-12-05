// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// Rotates the node's colour bytes and their steps one place down.
void func_8002FFA0(D_80077B14_Node* node) {
    s32 t;
    s8 s;

    t = node->unkC.c.r;
    // !FAKE: a second set of t that combine folds into the load; its refs
    // rank t first in local-alloc (v0), as in the ROM. Plain rotation: 20.
    t &= 0xFF;
    node->unkC.c.r = node->unkC.c.g;
    node->unkC.c.g = node->unkC.c.b;
    node->unkC.c.b = t;
    s = node->unkC.c.step[0];
    node->unkC.c.step[0] = node->unkC.c.step[1];
    node->unkC.c.step[1] = node->unkC.c.step[2];
    node->unkC.c.step[2] = s;
}
