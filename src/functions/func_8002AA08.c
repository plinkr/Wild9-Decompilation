// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "decomp.h"
#include "actor.h"

// Finds in list `list` the object of class `classId` and, unless `variant` is
// negative, that variant.
Entity* func_8002AA08(s32 list, s32 classId, s32 variant) {
    Entity* ent;

    for (ent = g_EntityLists[list]; ent != NULL; ent = ent->next) {
        EntityData* data = ent->data;

        if (data->classId == classId &&
            (variant < 0 || variant == data->variant)) {
            return ent;
        }
    }
    return NULL;
}
