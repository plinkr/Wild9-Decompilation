// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "world.h"

void func_80052108(void) {
    s32 pos[3];
    s32 vel[3];
    D_80077B14_Node* node;

    if (g_PlayerEntity == NULL) {
        return;
    }
    pos[0] =
        g_PlayerEntity->matrix.t[0] + ((func_8001F7EC(12000) - 6000) << 12);
    pos[1] = g_PlayerEntity->matrix.t[1] - (6000 << 12);
    pos[2] =
        g_PlayerEntity->matrix.t[2] + ((func_8001F7EC(12000) - 6000) << 12);
    vel[0] = 0xF000;
    vel[1] = 0xE6000;
    vel[2] = 0;
    node = func_80027B64(0x1C, pos, vel, 4);
    if (node != NULL) {
        node->unkC.c.unk6 = 0x20;
        node->unkC.c.r = 0x10;
        node->unkC.c.g = 0x30;
        node->unkC.c.b = 0;
        node->sprite->unk4 = 0x20;
    }
}
