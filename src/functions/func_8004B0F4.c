// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "actor.h"
#include "entity_event.h"

void func_8004B0F4(void) {
    s32 i;
    Entity* ent;
    EntityData* data;

    for (i = 0; i < ENTITY_LIST_COUNT; i++) {
        for (ent = g_EntityLists[i]; ent != NULL; ent = ent->next) {
            data = ent->data;
            if (data->flags.half[0] & ENTITY_DEAD) {
                EntityFireEvent(data, ENTITY_EVENT_DEATH);
            }
            if (!(data->flags.half[0] & ENTITY_REMOVE)) {
                func_8004B070(data);
            }
            if (data->flags.half[0] & ENTITY_NEW) {
                data->flags.half[0] &= ~ENTITY_NEW;
            }
        }
    }
}
