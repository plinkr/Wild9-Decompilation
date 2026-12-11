// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "rng.h"

void func_8002FFD4(D_80077B14_Node* node) {
    if (node->unkC.c.unk6 == 1) {
        if ((node->sprite->unk18 = D_8007C8C0[53].obj) != NULL) {
            node->unkA = 0;
            node->sprite->unk4 = 0x100;
            node->sprite->unk0 = 0;
            node->sprite->unk2 = 0x100;
            node->unkC.c.r = 0x20;
            node->unkC.c.g = 0x20;
            node->unkC.c.b = 0;
            node->unk20 = 0;
            node->unk24 = 0;
            node->unk28 = 0;
            node->unk2C = 0;
            node->unk30 = 0;
            node->unk34 = 0;
            node->unk3C = RngNext();
            node->unkC.c.unk6 = 100;
            node->unk4C = NULL;
        }
    }
}
