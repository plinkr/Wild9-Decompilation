// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// Copies the first 0x30 bytes of `saved` over the spawn point, keeping its
// link and its spawned object.
void func_8004B260(D_8007768C_Node* node, D_8007768C_Node* saved) {
    D_8007768C_Node* next = node->next;
    Entity* ent = node->unk8;

    func_8001FA28(node, saved, 0x30);
    node->next = next;
    node->unk8 = ent;
}
