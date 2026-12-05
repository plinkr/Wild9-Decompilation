// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// Rotates the node's colour bytes and their steps one place down and returns
// the old red. The return is what keeps red in $v0: local-alloc gives a value
// copied to a hard register that register before it ranks the other bytes.
s32 func_8002FFA0(D_80077B14_Node* node) {
    s32 t;
    s8 s;

    t = node->unkC.c.r;
    node->unkC.c.r = node->unkC.c.g;
    node->unkC.c.g = node->unkC.c.b;
    node->unkC.c.b = t;
    s = node->unkC.c.step[0];
    node->unkC.c.step[0] = node->unkC.c.step[1];
    node->unkC.c.step[1] = node->unkC.c.step[2];
    node->unkC.c.step[2] = s;
    return t;
}
