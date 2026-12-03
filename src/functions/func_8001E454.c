// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Merges a free block with the free blocks right after and right before it.
void func_8001E454(D_80075F0C_Block* block) {
    D_80075F0C_Block* other;
    D_80075F0C_Block* next;
    D_80075F0C_Block* link;

    other = block->unk8;
    if (other != NULL && other == block->next) {
        block->unk10 += other->unk10 - (s32)sizeof(D_80075F0C_Block);
        D_80077554--;
        next = other->next;
        block->next = next;
        if (next != NULL) {
            next->prev = block;
        }
        link = other->unk8;
        block->unk8 = link;
        if (link != NULL) {
            link->unkC = block;
        } else {
            D_8007D1B0[1] = block;
        }
    }
    other = block->unkC;
    if (other != NULL && other == block->prev) {
        other->unk10 += block->unk10 - (s32)sizeof(D_80075F0C_Block);
        D_80077554--;
        next = block->next;
        other->next = next;
        if (next != NULL) {
            next->prev = other;
        }
        link = block->unk8;
        other->unk8 = link;
        if (link != NULL) {
            link->unkC = other;
        } else {
            D_8007D1B0[1] = other;
        }
    }
}
