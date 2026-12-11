// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "camera.h"
#include "rng.h"

void func_80050F60(void* pos, s32 speed, s32 value) {
    s32 vel[3];
    D_80077B14_Node* node;

    vel[0] = speed;
    vel[1] = 0;
    vel[2] = 0;
    VectorRotateZ(vel, RngBelow(0x1000));
    VectorRotateX(vel, RngBelow(0x1000));
    vel[0] <<= 12;
    vel[1] <<= 12;
    vel[2] <<= 12;
    node = func_80027B64(9, pos, vel, 100);
    if (node != NULL) {
        node->unkC.c.unk6 = 60;
        node->unkC.c.step[0] = -8;
        node->unkC.c.step[1] = -4;
        node->unkC.c.step[2] = -8;
        node->unk42 = -40;
        node->unk44 = -5;
        node->sprite->unk4 = value;
    }
}
