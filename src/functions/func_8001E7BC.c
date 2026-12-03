// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Allocates size bytes from the start of the first free block that can hold
// them and puts the block at the head of the used list.
void* func_8001E7BC(s32 size) {
    D_80075F0C_Block* block;
    D_80075F0C_Block* rest;
    D_80075F0C_Block* next;
    D_80075F0C_Block* link;
    D_80075F0C_Block* head;
    s32 left;

    if (size <= 0) {
        return NULL;
    }
    size = (size + 3) & ~3;
    for (block = D_8007D1B0[0]; block != NULL; block = block->unk8) {
        left = -block->unk10 - size;
        if (left < 0) {
            continue;
        }
        if (left > (s32)sizeof(D_80075F0C_Block)) {
            rest = (D_80075F0C_Block*)((u8*)block +
                                       (size + sizeof(D_80075F0C_Block)));
            rest->unk10 = sizeof(D_80075F0C_Block) - left;
            D_80077554++;
            next = block->next;
            rest->next = next;
            if (next != NULL) {
                next->prev = rest;
            }
            rest->prev = block;
            link = block->unkC;
            block->next = rest;
            rest->unkC = link;
            if (link != NULL) {
                link->unk8 = rest;
            } else {
                D_8007D1B0[0] = rest;
            }
            link = block->unk8;
            rest->unk8 = link;
            if (link != NULL) {
                link->unkC = rest;
            } else {
                D_8007D1B0[1] = rest;
            }
        } else {
            left = 0;
            if (block->unkC != NULL) {
                block->unkC->unk8 = block->unk8;
            } else {
                D_8007D1B0[0] = block->unk8;
            }
            if (block->unk8 != NULL) {
                block->unk8->unkC = block->unkC;
            } else {
                D_8007D1B0[1] = block->unkC;
            }
        }
        block->unk10 = -block->unk10 - left;
        head = D_8007D1B0[2];
        block->unk8 = head;
        if (head != NULL) {
            head->unkC = block;
        }
        D_80077550++;
        block->unkC = NULL;
        D_8007D1B0[2] = block;
        return block + 1;
    }
    return NULL;
}
