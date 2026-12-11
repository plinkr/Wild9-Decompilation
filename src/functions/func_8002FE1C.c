// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "frame.h"
#include "rng.h"

void func_8002FE1C(D_80077B14_Node* node) {
    if (!(g_LogicFrameCount & 0xF)) {
        node->unk2C = (RngNext() & 1) ? -0x2000 : 0x2000;
        node->unk34 = (RngNext() & 1) ? -0x2000 : 0x2000;
    }
    if (node->unk20 > 0x19000 && node->unk2C > 0) {
        node->unk2C = -0x2000;
    }
    if (node->unk20 < -0x19000 && node->unk2C < 0) {
        node->unk2C = 0x2000;
    }
    if (node->unk28 > 0x19000 && node->unk34 > 0) {
        node->unk34 = -0x2000;
    }
    if (node->unk28 < -0x19000 && node->unk34 < 0) {
        node->unk34 = 0x2000;
    }
    if (node->unkC.c.unk6 == 1) {
        if ((node->sprite->unk18 = D_8007C8C0[17].obj) != NULL) {
            node->unkA = 0;
            node->sprite->unk4 = 0x100;
            node->sprite->unk0 = 0;
            node->sprite->unk2 = 0x200;
            node->unkC.c.r = 0x30;
            node->unkC.c.g = 0x30;
            node->unkC.c.b = 0x40;
            node->unkC.c.unk6 = 100;
            node->unk4C = NULL;
        }
    }
}
