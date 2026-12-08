// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

// Finds in list `list` the object whose data has type `type` and, unless
// `subtype` is negative, that subtype.
Entity* func_8002AA08(s32 list, s32 type, s32 subtype) {
    Entity* ent;

    for (ent = g_EntityLists[list]; ent != NULL; ent = ent->next) {
        EntityData* data = ent->data;

        if (data->unkA == type && (subtype < 0 || subtype == data->unk9)) {
            return ent;
        }
    }
    return NULL;
}
