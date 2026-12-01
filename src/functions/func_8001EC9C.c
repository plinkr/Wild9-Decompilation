// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "decomp.h"
#include "globals.h"

u32 func_8001EC9C(void) {
    D_80075F0C_Block* node;
    u32 total = 0;

    for (node = D_8007D1B0[0]; node != NULL; node = node->unk8) {
        total -= node->unk10;
    }
    return total;
}
