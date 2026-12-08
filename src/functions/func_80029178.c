// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "decomp.h"

// Unlinks `ent` from its list (EntityData.unk8), whose head is in
// g_EntityLists and tail in D_80081278.
void func_80029178(Entity* ent) {
    EntityData* data = ent->data;
    Entity* prev = ent->prev;
    Entity* next = ent->next;

    if (prev != NULL) {
        prev->next = next;
    }
    if (next != NULL) {
        next->prev = prev;
    }
    if (g_EntityLists[data->unk8] == ent) {
        g_EntityLists[data->unk8] = next;
    }
    if (D_80081278[data->unk8] == ent) {
        D_80081278[data->unk8] = prev;
    }
}
