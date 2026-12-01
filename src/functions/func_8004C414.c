// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

D_8007768C_Node* func_8004C414(s32 arg0) {
    D_8007768C_Node* node;

    node = D_8007768C->unk10;
    while (node != NULL && (node->unk8 != NULL || node->unkC != arg0)) {
        node = node->next;
    }
    return node;
}
