// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Allocates size bytes from the end of the last free block that can hold
// them, searching the free list backwards.
void* func_8001E920(s32 size) {
    D_80075F0C_Block* block;
    D_80075F0C_Block* used;
    D_80075F0C_Block* next;
    D_80075F0C_Block* head;
    s32 free;
    s32 left;

    if (size <= 0) {
        return NULL;
    }
    size = (size + 3) & ~3;
    for (block = D_8007D1B0[1]; block != NULL; block = block->unkC) {
        free = -block->unk10;
        left = free - size;
        if (left <= 0) {
            continue;
        }
        used = block;
        if (left > (s32)sizeof(D_80075F0C_Block)) {
            block->unk10 = sizeof(D_80075F0C_Block) - left;
            D_80077554++;
            used = (D_80075F0C_Block*)((u8*)block + left);
            used->unk10 = size;
            next = block->next;
            used->next = next;
            if (next != NULL) {
                next->prev = used;
            }
            used->prev = block;
            block->next = used;
        } else {
            block->unk10 = free;
            if (block->unk8 != NULL) {
                block->unk8->unkC = block->unkC;
            } else {
                D_8007D1B0[1] = block->unkC;
            }
            if (used->unkC != NULL) {
                used->unkC->unk8 = used->unk8;
            } else {
                D_8007D1B0[0] = used->unk8;
            }
        }
        head = D_8007D1B0[2];
        used->unk8 = head;
        if (head != NULL) {
            head->unkC = used;
        }
        D_80077550++;
        used->unkC = NULL;
        D_8007D1B0[2] = used;
        return used + 1;
    }
    return NULL;
}
