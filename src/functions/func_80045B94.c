// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_80045B94(D_80077B14_Node* node) {
    if (node->unk1C < -0x1900000) {
        func_80027C48(node);
    } else {
        node->unk14 -= D_8007D2A0[0] >> 1;
        node->unk18 -= D_8007D2A0[1] >> 1;
    }
}
