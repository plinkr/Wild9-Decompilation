// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "actor.h"

// Runs the D_8006FCD8 handler of each spot of the objects in g_EntityLists.
void func_8004E9A8(void) {
    Entity* ent;
    EntityData* data;
    EntityPoint* spot;
    s32 i;
    s32 list;

    for (list = 0; list < ENTITY_LIST_COUNT; list++) {
        for (ent = g_EntityLists[list]; ent != NULL; ent = ent->next) {
            data = ent->data;
            if (data->flags.half[0] & ENTITY_NEW) {
                continue;
            }
            if (!(data->props.flags & 8)) {
                continue;
            }
            spot = data->points;
            for (i = 0; i < data->boxCounts[5]; spot++, i++) {
                if (spot->id < 0x4C) {
                    D_8006FCD8[spot->id](ent, data, spot);
                }
            }
        }
    }
}
