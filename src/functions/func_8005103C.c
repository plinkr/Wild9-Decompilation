// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8005103C(void* pos) {
    s32 vel[3];
    s32 vy;
    D_80077B14_Node* node;

    vy = -0x40000 - ((func_8001F7B4() & 0x7F) << 12);
    vel[0] = 0;
    vel[1] = vy;
    vel[2] = 0;
    node = func_80027B64(14, pos, vel, 0x24);
    if (node != NULL) {
        node->unk12 = 30;
        node->unk30 = 0x20000;
        node->unkC.c.r = 0x80;
        node->unkC.c.g = 0x80;
        node->unkC.c.b = 0x80;
        node->unkC.c.unk3 = -8;
        node->unk10 = -8;
        node->unk11 = -8;
    }
}
