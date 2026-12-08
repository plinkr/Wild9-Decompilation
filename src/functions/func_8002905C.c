// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "decomp.h"

void func_8002905C(Entity* ent) {
    EntityData* data = ent->data;

    ent->prev = NULL;
    ent->next = g_EntityLists[data->unk8];
    if (g_EntityLists[data->unk8] != NULL) {
        g_EntityLists[data->unk8]->prev = ent;
    }
    g_EntityLists[data->unk8] = ent;
    if (D_80081278[data->unk8] == NULL) {
        D_80081278[data->unk8] = ent;
    }
}
