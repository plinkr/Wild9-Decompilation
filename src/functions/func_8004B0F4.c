// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8004B0F4(void) {
    s32 i;
    Entity* ent;
    EntityData* data;

    for (i = 0; i < 15; i++) {
        for (ent = g_EntityLists[i]; ent != NULL; ent = ent->next) {
            data = ent->data;
            if (data->unk4.half[0] & 1) {
                func_80029EF4(data, 7);
            }
            if (!(data->unk4.half[0] & 0x10)) {
                func_8004B070(data);
            }
            if (data->unk4.half[0] & 0x200) {
                data->unk4.half[0] &= ~0x200;
            }
        }
    }
}
