// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Checks that block is in the heap and that its links agree with its
// neighbours'; returns 0 or a negative error code.
s32 func_8001E340(D_80075F0C_Block* block, s32 checkList) {
    D_80075F0C_Block* cur;

    for (cur = D_80075F0C; cur != NULL; cur = cur->next) {
        if (block == cur) {
            if (cur->next != NULL && cur->next->prev != cur) {
                return -1;
            }
            if (block->prev != NULL && block->prev->next != block) {
                return -2;
            }
            if (checkList != 0) {
                if (block->unk8 != NULL && block->unk8->unkC != block) {
                    return -3;
                }
                if (block->unkC != NULL && block->unkC->unk8 != block) {
                    return -4;
                }
            }
            return 0;
        }
    }
    return -5;
}
