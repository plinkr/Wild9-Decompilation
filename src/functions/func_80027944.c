// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"
#include "heap.h"

// Allocates a pool of `count` nodes, each with its own sprite, and chains
// them all into the free list.
void func_80027944(u32 count) {
    D_80077B14_Node* node;
    D_80077B14_Node* next;
    D_800278E0_Sprite* sprite;
    u32 i;

    D_80077B14 = HeapAlloc(count * sizeof(D_80077B14_Node));
    sprite = HeapAlloc(count * sizeof(D_800278E0_Sprite));
    next = D_80077B14;
    D_80077754 = sprite;
    D_80077BD0 = count;
    node = NULL;
    for (i = 0; i < count; i++) {
        node = next;
        node->next = node + 1;
        node->sprite = sprite;
        next = node->next;
        node->index = i;
        sprite++;
    }
    node->next = NULL;
    D_80077904 = 0;
    D_800779A0 = NULL;
    D_80077980 = D_80077B14;
}
