// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_80030118(D_80077B14_Node* node) {
    if (node->unkC.c.unk6 == 1 && (node->unkC.color.word & 0xFFFFFF)) {
        node->unkC.c.unk6 = 1000;
        node->unk24 = -node->unk24 / 2;
    }
}
