// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Shrinks the allocation at ptr to size bytes and frees the rest when it can
// hold a block header.
void* func_8001E710(void* ptr, s32 size) {
    D_80075F0C_Block* block;
    D_80075F0C_Block* rest;
    D_80075F0C_Block* next;
    s32 left;

    if (size > 0) {
        block = (D_80075F0C_Block*)ptr - 1;
        if (block->unk10 < size) {
            return NULL;
        }
        left = block->unk10 - size;
        if (left <= (s32)sizeof(D_80075F0C_Block)) {
            return ptr;
        }
        rest =
            (D_80075F0C_Block*)((u8*)block + (size + sizeof(D_80075F0C_Block)));
        rest->unk10 = sizeof(D_80075F0C_Block) - left;
        D_80077554++;
        block->unk10 = size;
        next = block->next;
        rest->next = next;
        if (next != NULL) {
            next->prev = rest;
        }
        block->next = rest;
        rest->prev = block;
        func_8001E53C(rest);
        func_8001E454(rest);
        return ptr;
    }
    return NULL;
}
