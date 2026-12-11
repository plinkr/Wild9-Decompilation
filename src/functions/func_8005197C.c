// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "rng.h"

void func_8005197C(void* pos, s32 value) {
    s32 vel[3];
    D_80077B14_Node* node;
    s32 rnd;

    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    node = func_80027B64(7, pos, vel, 0x20);
    if (node != NULL) {
        rnd = RngNext() & 0x1F;
        node->unkC.c.r = 0x80 - rnd;
        node->unkC.c.g = 0x70 - rnd;
        node->unkC.c.b = 0x60 - rnd;
        rnd = RngRange(-16, -12);
        node->unkC.c.step[0] = rnd;
        node->unkC.c.step[1] = rnd;
        node->unkC.c.step[2] = rnd;
        node->sprite->unk4 = value;
    }
}
