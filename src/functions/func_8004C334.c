// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "heap.h"

// Gives the object a spawn point of its own, followed by its saved copy.
void func_8004C334(Entity* ent) {
    EntityData* data = ent->data;
    D_8007768C_Node* node;

    node = data->spawnPoint;
    if (node == NULL) {
        node = HeapAlloc(sizeof(D_8007768C_Node) * 2);
        if (node != NULL) {
            data->spawnPoint = node;
            data->flags.half[0] |= 0x80;
            node->next = D_8007768C->unk10;
            D_8007768C->unk10 = node;
            D_8007768C->unk0++;
            node->unk4 = 0;
            node->unk8 = ent;
            node->unkC = data->classId;
            node->unkE = data->variant;
            node->unk10 = 9;
            node->unk18 = data->unk3E8;
            node->unk1A = data->unk3EA;
            node->unk1C = data->unk3EC;
            node->unk1E = data->unk3EE;
            node->unk2C = 0;
            node->unk2E = 0;
            node[1].unk10 = 0;
        }
    }
}
