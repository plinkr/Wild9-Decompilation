// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

s32 func_8004B2A8(D_8007768C_Node* node) {
    if (node->unkC == 0xD && (u8)node->unk4 == 0x14) {
        return 1;
    }
    if (node->unkC == 0xA4 && (u8)node->unk4 == 0x64) {
        return 1;
    }
    return 0;
}
