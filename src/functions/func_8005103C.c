// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "rng.h"

void func_8005103C(void* pos) {
    s32 vel[3];
    s32 vy;
    D_80077B14_Node* node;

    vy = -0x40000 - ((RngNext() & 0x7F) << 12);
    vel[0] = 0;
    vel[1] = vy;
    vel[2] = 0;
    node = func_80027B64(14, pos, vel, 0x24);
    if (node != NULL) {
        node->unkC.c.unk6 = 30;
        node->unk30 = 0x20000;
        node->unkC.c.r = 0x80;
        node->unkC.c.g = 0x80;
        node->unkC.c.b = 0x80;
        node->unkC.c.step[0] = -8;
        node->unkC.c.step[1] = -8;
        node->unkC.c.step[2] = -8;
    }
}
