// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "decomp.h"

// Links `ent` at the tail of its list (EntityData.unk8).
void func_800290EC(Entity* ent) {
    EntityData* data = ent->data;

    ent->prev = D_80081278[data->unk8];
    ent->next = NULL;
    if (D_80081278[data->unk8] != NULL) {
        D_80081278[data->unk8]->next = ent;
    }
    D_80081278[data->unk8] = ent;
    if (D_80081218[data->unk8] == NULL) {
        D_80081218[data->unk8] = ent;
    }
}
