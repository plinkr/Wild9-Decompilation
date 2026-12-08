// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8003DB94(Entity* ent, s32* offset) {
    s32 vel[3];
    s32 pos[3];
    D_80077B14_Node* node;
    s32 i;

    pos[0] = offset[0] + ent->matrix.t[0];
    pos[1] = offset[1] + ent->matrix.t[1];
    pos[2] = offset[2] + ent->matrix.t[2];
    for (i = 0; i < 6; i++) {
        vel[0] = func_8001F820(-50, 50) << 12;
        vel[1] = func_8001F820(-32, 32) << 12;
        vel[2] = func_8001F820(-50, 50) << 12;
        node = func_80027B64(1, pos, vel, 0);
        if (node != NULL) {
            node->unkC.c.r = func_8001F820(0x40, 0x80);
            node->unkC.c.g = func_8001F820(0x40, 0x80);
            node->unkC.c.b = func_8001F820(0x40, 0x80);
            node->unk30 = 0x4000;
            node->sprite->unk4 = func_8001F820(0x19, 0xCC);
        }
    }
    func_8004F5F4(0x34, 0x3FFF, 0x40, 1);
}
