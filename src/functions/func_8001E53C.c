// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8001E53C(D_80075F0C_Block* block) {
    D_80075F0C_Block* prev = block->prev;
    D_80075F0C_Block* next;

    while (1) {
        if (prev == NULL) {
            block->unkC = NULL;
            next = D_8007D1B0[0];
            block->unk8 = next;
            if (next != NULL) {
                next->unkC = block;
            } else {
                D_8007D1B0[1] = block;
            }
            D_8007D1B0[0] = block;
            return;
        }
        if (prev->unk10 < 0) {
            block->unkC = prev;
            next = prev->unk8;
            block->unk8 = next;
            if (next != NULL) {
                next->unkC = block;
            } else {
                D_8007D1B0[1] = block;
            }
            prev->unk8 = block;
            return;
        }
        prev = prev->prev;
    }
}
