// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Frees the allocation at ptr after checking its links; returns its size, or
// 0 when it is not a valid used block.
s32 func_8001EA44(void* ptr) {
    D_80075F0C_Block* block;
    D_80075F0C_Block* prev;
    D_80075F0C_Block* next;
    s32 size;

    if (ptr == NULL) {
        return 0;
    }
    block = (D_80075F0C_Block*)ptr - 1;
    size = block->unk10;
    prev = block->unkC;
    next = block->unk8;
    if (size == 0) {
        return 0;
    }
    if (block->prev != NULL && block->prev->next != block) {
        return 0;
    }
    if (block->next != NULL && block->next->prev != block) {
        return 0;
    }
    if (block->unkC != NULL && block->unkC->unk8 != block) {
        return 0;
    }
    if (block->unk8 != NULL && block->unk8->unkC != block) {
        return 0;
    }
    block->unk10 = -size;
    if (prev != NULL) {
        prev->unk8 = next;
    } else {
        D_8007D1B0[2] = next;
    }
    if (next != NULL) {
        next->unkC = prev;
    }
    D_80077550--;
    func_8001E53C(block);
    func_8001E454(block);
    return size;
}
