// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "rng.h"

void func_80030160(D_80077B14_Node* node) {
    if (node->unkC.c.unk6 == 1) {
        if ((node->sprite->unk18 = D_8007C8C0[17].obj) != NULL) {
            node->unkA = 0;
            node->sprite->unk4 = 0x300;
            node->sprite->unk0 = 0;
            node->sprite->unk2 = 0x100;
            node->unk24 = -node->unk24 / 2;
            node->unk3C = RngNext();
            node->unkC.c.unk6 = 100;
            node->unk4C = NULL;
        }
    }
}
