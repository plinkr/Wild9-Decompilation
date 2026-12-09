// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"
#include "heap.h"

// Allocates `count` objects and their data blocks in one buffer (the
// objects first) and chains the objects into the free list D_80077A20; then
// empties the 15 lists and the object type table D_8007CDD8.
void func_80028840(s32 count) {
    Entity* ent;
    EntityData* data;
    s32 i;

    D_800778AC = count;
    ent = HeapAlloc(count * (sizeof(Entity) + sizeof(EntityData)));
    D_80077B8C = ent;
    D_80077A20 = ent;
    D_80077A90 = 1;
    data = (EntityData*)(ent + D_800778AC);
    for (i = 0; i < D_800778AC; i++) {
        ent->next = ent + 1;
        ent->prev = ent - 1;
        ent->data = data;
        ent++;
        data->unk0 = 0;
        data++;
    }
    ent[-1].next = NULL;
    D_80077B8C->prev = NULL;
    for (i = 0; i < 15; i++) {
        g_EntityLists[i] = NULL;
        D_80081278[i] = NULL;
    }
    for (i = 0xEF; i >= 0; i--) {
        D_8007CDD8[i] = NULL;
    }
    D_80077A64 = 0;
}
