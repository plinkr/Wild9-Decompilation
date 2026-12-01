// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8002E3CC(D_80077B14_Node* node) {
    node->sprite->unk4 += 0xC;
    if (node->sprite->unk4 > 0x180) {
        node->sprite->unk4 = 0x180;
    }
}
