// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8003D864(void) {
    s32 vel[3];
    s32 pos[3];
    D_80077B14_Node* node;
    s32 count;
    s32 i;

    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    count = D_80077A44->unkA8;
    for (i = 0; i < count; i++) {
        pos[0] = (D_80077C08[0] + (func_8001F7B4() & D_80077A44->unkC4) +
                  D_80077A44->unkC8)
                 << 12;
        pos[1] = (D_80077C08[1] + (func_8001F7B4() & D_80077A44->unkCC) +
                  D_80077A44->unkD0)
                 << 12;
        pos[2] = (D_80077C08[2] + (func_8001F7B4() & D_80077A44->unkD4) +
                  D_80077A44->unkD8)
                 << 12;
        if (D_80077A44->unkDC == 1) {
            pos[2] += D_80077824 << 12;
        }
        node = func_80027B64(D_80077A44->unk94, pos, vel, 5);
        if (node != NULL) {
            node->unk4C = func_8003D634;
            node->unkC.c.r = D_80077A44->unk9C;
            node->unkC.c.g = D_80077A44->unkA0;
            node->unkC.c.b = D_80077A44->unkA4;
            node->sprite->unk4 = D_80077A44->unk98;
        }
    }
}
