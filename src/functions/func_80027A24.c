// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

// Moves the first free node to the head of the active list. With fewer than
// 0x18 nodes left only a request with flag 0x80 gets one, with fewer than
// 0x32 only one with 0x80 or 0x100.
D_80077B14_Node* func_80027A24(s32 flags) {
    D_80077B14_Node* node;

    if (D_80077BD0 - D_80077904 < 0x18 && !(flags & 0x80)) {
        return NULL;
    }
    if (D_80077BD0 - D_80077904 < 0x32 && !(flags & 0x180)) {
        return NULL;
    }
    node = D_80077980;
    if (node != NULL) {
        D_80077904++;
        node->sprite = &D_80077754[node->index];
        D_80077980 = node->next;
        if (D_800779A0 != NULL) {
            D_800779A0->prev = node;
        }
        node->prev = NULL;
        node->next = D_800779A0;
        D_800779A0 = node;
    }
    return node;
}
