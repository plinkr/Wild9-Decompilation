// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "actor.h"

void func_8004B1BC(void) {
    s32 i;
    Entity* ent;
    EntityData* data;

    for (i = 0; i < ENTITY_LIST_COUNT; i++) {
        for (ent = g_EntityLists[i]; ent != NULL; ent = ent->next) {
            data = ent->data;
            // Two tests: joined with && GCC merges both masks in one compare.
            if (!(data->flags.half[0] & 0x211)) {
                if (data->flags.half[0] & 0x8000) {
                    func_8004B070(data);
                }
            }
        }
    }
}
