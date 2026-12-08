// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8003F3C0(Entity* ent, s32 arg1) {
    s32 pos[3];
    s32 vel[3];
    D_80077B14_Node* node;
    s32 shade;

    if (D_80077838 & 1) {
        return;
    }
    if (arg1 >= 31) {
        pos[0] = ent->matrix.t[0];
        pos[1] = ent->matrix.t[1];
        pos[2] = ent->matrix.t[2];
        vel[0] = func_8001F820(-1, 1) << 12;
        vel[1] = func_8001F820(-1, 1) << 12;
        vel[2] = func_8001F820(-20, -50) << 12;
        node = func_80027B64(1, pos, vel, 0);
        if (node == NULL) {
            return;
        }
        shade = func_8001F820(0x40, 0x80);
        node->unkC.c.r = shade;
        node->unkC.c.g = shade;
        node->unkC.c.b = shade;
        node->unkC.c.step[0] = -3;
        node->unkC.c.step[1] = -3;
        node->unkC.c.step[2] = -3;
        node->sprite->unk4 = func_8001F820(0x1E, 0x3C);
    } else {
        pos[0] = ent->matrix.t[0];
        pos[1] = ent->matrix.t[1];
        pos[2] = ent->matrix.t[2];
        vel[0] = func_8001F820(-1, 1) << 12;
        vel[1] = func_8001F820(-1, 1) << 12;
        vel[2] = func_8001F820(-20, -50) << 12;
        node = func_80027B64(7, pos, vel, 0);
        if (node == NULL) {
            return;
        }
        node->unkC.c.r = 0x70;
        node->unkC.c.g = 0x70;
        node->unkC.c.b = 0x70;
        node->unkC.c.step[0] = -3;
        node->unkC.c.step[1] = -3;
        node->unkC.c.step[2] = -3;
        node->unk44 = -5;
        node->sprite->unk4 = func_8001F820(0x1E, 0x3C);
    }
}
