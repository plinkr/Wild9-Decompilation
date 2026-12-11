// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "rng.h"

void func_8003DCC0(Entity* ent) {
    s32 vel[3];
    s32 pos[3];
    D_80077B14_Node* node;
    s32 i;

    pos[0] = ent->matrix.t[0];
    pos[1] = ent->matrix.t[1];
    pos[2] = ent->matrix.t[2];
    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    node = func_80027B64(1, pos, vel, 0);
    if (node != NULL) {
        node->unkC.c.r = RngRange(0x40, 0x80);
        node->unkC.c.g = RngRange(0x40, 0x80);
        node->unkC.c.b = RngRange(0x40, 0x80);
        node->sprite->unk4 = 0x100;
    }
    for (i = 0; i < 12; i++) {
        vel[0] = RngRange(-50, 50) << 12;
        vel[1] = RngRange(-10, 32) << 12;
        vel[2] = RngRange(-50, 50) << 12;
        node = func_80027B64(1, pos, vel, 0);
        if (node != NULL) {
            node->unkC.c.r = RngRange(0x40, 0x80);
            node->unkC.c.g = RngRange(0x40, 0x80);
            node->unkC.c.b = RngRange(0x40, 0x80);
            node->unk30 = 0x6000;
            node->sprite->unk4 = RngRange(0x19, 0x66);
        }
    }
    func_8004F5F4(0x58, 0xFFF, 0x40, 1);
}
