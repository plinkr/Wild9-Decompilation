// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8003DE34(Entity* ent, s32* offset, s32 arg2, s32 arg3) {
    s32 pos[3];
    s32 vel[3];
    D_80077B14_Node* node;
    s32 shade;
    s32 i;

    if (arg3 < 0) {
        offset[0] -= offset[0] >> 2;
    }
    pos[0] = ent->matrix.t[0] + (offset[0] << 12);
    pos[1] = ent->matrix.t[1] + (offset[1] << 12);
    pos[2] = ent->matrix.t[2] + (offset[2] << 12);
    for (i = 0; i < 20; i++) {
        if (arg2 == 0) {
            vel[0] = func_8001F820(-5, 25) << 12;
        } else if (arg2 == 1) {
            vel[0] = func_8001F820(-25, 5) << 12;
        } else {
            vel[0] = func_8001F820(-15, 15) << 12;
        }
        vel[1] = func_8001F820(-70, 15) << 12;
        vel[2] = func_8001F820(-25, 25) << 12;
        if (arg3 < 0) {
            vel[2] >>= 2;
            vel[0] >>= 1;
            vel[1] >>= 1;
        }
        node = func_80027B64(1, pos, vel, 0);
        if (node != NULL) {
            shade = func_8001F820(0x40, 0x80);
            node->unkC.c.r = shade;
            node->unkC.c.g = shade;
            node->unkC.c.b = shade;
            node->unkC.c.step[0] = -3;
            node->unkC.c.step[1] = -3;
            node->unkC.c.step[2] = -3;
            node->unk30 = 0x8000;
            if (arg3 < 0) {
                node->sprite->unk4 = func_8001F820(3, 5);
                i = 20;
            } else {
                node->sprite->unk4 = func_8001F820(3, 5);
            }
        }
    }
}
