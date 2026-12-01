// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_8001ECCC(void) {
    D_80075F0C_Block* block = D_8007D1B0[0];
    s32 min = 0;

    while (block != NULL) {
        s32 size = block->unk10;

        if (size < min) {
            min = size;
        }
        block = block->unk8;
    }
    return -min;
}
