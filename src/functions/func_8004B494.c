// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "heap.h"

void func_8004B494(void) {
    D_8007768C_Node* saved = D_80077690;
    D_8007768C_Node** link = &D_8007768C->unk10;
    D_8007768C_Node* node;

    for (node = D_8007768C->unk10; node != NULL; node = node->next) {
        if (node->unk10 & 8) {
            if (node->unk10 & 0x10) {
                *link = node->next;
                HeapFree(node);
                D_8007768C->unk0--;
                continue;
            }
            func_8004B260(node + 1, node);
        } else {
            func_8004B260(saved, node);
            saved++;
        }
        *link = node;
        link = &node->next;
    }
}
