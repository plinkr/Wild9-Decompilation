// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_80030118(D_80077B14_Node* node) {
    if (node->unk12 == 1 && (node->unkC.word & 0xFFFFFF)) {
        node->unk12 = 1000;
        node->unk24 = -node->unk24 / 2;
    }
}
