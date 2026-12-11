// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "rng.h"

void func_8003E46C(Entity* ent, s32* offset, s32 shade) {
    s32 vel[3];
    s32 pos[3];
    D_80077B14_Node* node;

    if ((D_80077838 + 2) & 1) {
        return;
    }
    pos[0] = offset[0];
    pos[1] = offset[1];
    pos[2] = offset[2];
    VectorRotateY(pos, -D_80077BC8);
    pos[0] <<= 12;
    pos[1] <<= 12;
    pos[2] <<= 12;
    pos[0] += ent->matrix.t[0];
    pos[1] += (D_80077C08[1] - 70) << 12;
    pos[2] += ent->matrix.t[2];
    vel[0] = (RngRange(-4, 4) + (D_80077BC8 >> 5)) << 12;
    vel[1] = RngRange(-4, 4) << 12;
    vel[2] = -0x14000;
    node = func_80027B64(6, pos, vel, 0);
    if (node != NULL) {
        node->unkC.c.r = shade;
        node->unkC.c.g = shade;
        node->unkC.c.b = shade;
        node->unkC.c.step[0] = -3;
        node->unkC.c.step[1] = -3;
        node->unkC.c.step[2] = -3;
        node->sprite->unk4 = 0x23;
    }
}
