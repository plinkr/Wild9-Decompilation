// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Frees the start of the allocation at ptr up to start and returns start.
// Returns ptr unchanged unless start is word aligned, inside the allocation
// and more than a block header past ptr.
void* func_8001E628(void* ptr, void* start) {
    D_80075F0C_Block* block;
    D_80075F0C_Block* rest;
    D_80075F0C_Block* next;
    D_80075F0C_Block* link;
    s32 cut;

    block = (D_80075F0C_Block*)ptr - 1;
    cut = (u8*)start - (u8*)ptr;
    if (cut <= (s32)sizeof(D_80075F0C_Block) || cut >= block->unk10 ||
        ((u32)start & 3)) {
        return ptr;
    }
    D_80077554++;
    rest = (D_80075F0C_Block*)start - 1;
    rest->unk10 = block->unk10 - cut;
    block->unk10 = sizeof(D_80075F0C_Block) - cut;
    next = block->next;
    rest->next = next;
    if (next != NULL) {
        next->prev = rest;
    }
    block->next = rest;
    rest->prev = block;
    link = block->unkC;
    rest->unkC = link;
    if (link != NULL) {
        link->unk8 = rest;
    } else {
        D_8007D1B0[2] = rest;
    }
    link = block->unk8;
    rest->unk8 = link;
    if (link != NULL) {
        link->unkC = rest;
    }
    func_8001E53C(block);
    func_8001E454(block);
    return start;
}
