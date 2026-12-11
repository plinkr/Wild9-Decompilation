// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "rng.h"

void func_8002EB3C(D_80077B14_Node* node) {
    s32 value;

    if (node->unkC.c.r <= 0x14) {
        if ((node->sprite->unk18 = D_8007C8C0[63].obj) == NULL) {
            node->unkC.c.unk6 = 1;
        } else {
            node->sprite->unk2 = 0;
            node->unkC.c.unk6 = 0x1E;
            node->unkC.c.r = 0x40;
            node->unkC.c.g = 0x40;
            node->unkC.c.b = 0x40;
            node->unkC.c.step[0] = 0x18;
            node->unkC.c.step[1] = 0x18;
            node->unkC.c.step[2] = 0x18;
            value = RngNext();
            if (value & 0x100) {
                value = (value & 0x3F) + 0x10;
            } else {
                value = -(value & 0x3F) - 0x10;
            }
            node->unk2C = value << 7;
            node->unk20 -= value << 12;
            value = RngNext();
            if (value & 0x100) {
                value = (value & 0x3F) + 0x10;
            } else {
                value = -(value & 0x3F) - 0x10;
            }
            node->unk34 = value << 7;
            node->unk28 -= value << 12;
            node->unk18 -= node->unk24;
            node->unk24 >>= 1;
            node->unk30 = -node->unk24 >> 5;
        }
        node->unk4C = func_8002EB10;
        node->unk44 = 0;
    }
}
