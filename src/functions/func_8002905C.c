// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "decomp.h"

// Links `ent` at the head of its list (EntityData.unk8).
void func_8002905C(Entity* ent) {
    EntityData* data = ent->data;

    ent->prev = NULL;
    ent->next = D_80081218[data->unk8];
    if (D_80081218[data->unk8] != NULL) {
        D_80081218[data->unk8]->prev = ent;
    }
    D_80081218[data->unk8] = ent;
    if (D_80081278[data->unk8] == NULL) {
        D_80081278[data->unk8] = ent;
    }
}
