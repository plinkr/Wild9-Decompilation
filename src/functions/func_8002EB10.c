// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8002EB10(D_80077B14_Node* node) {
    if (node->unkC.c.r >= 0xE0) {
        node->unkC.c.step[0] = -0x10;
        node->unkC.c.step[1] = -0x10;
        node->unkC.c.step[2] = -0x10;
        node->unk4C = NULL;
    }
}
