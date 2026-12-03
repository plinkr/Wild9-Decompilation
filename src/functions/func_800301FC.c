// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Twin of func_8003023C that passes the table D_8006E594 and the angle at
// unk50 instead of the descriptor at unk50.
void func_800301FC(D_80077B14_Node* node) {
    if (node->unkC.c.unk6 == 1) {
        func_800306DC(&D_8006E594, NULL, &node->unk14, node->unk50.val);
    }
}
