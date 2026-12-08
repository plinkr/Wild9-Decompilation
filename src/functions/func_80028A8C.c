// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "decomp.h"

// Releases what `ent` owns and pushes it onto the free list D_80077A20.
void func_80028A8C(Entity* ent) {
    EntityData* data = ent->data;

    data->unk0 = 0;
    if (data->unk3E4 != NULL) {
        func_8001EA44(data->unk3E4);
    }
    func_8004B024(data);
    if (ent->sprite != NULL) {
        func_80027C48(ent->sprite);
    }
    if (D_80077A20 != NULL) {
        D_80077A20->prev = ent;
    }
    ent->prev = NULL;
    ent->next = D_80077A20;
    D_80077A20 = ent;
    if (ent->parts != NULL) {
        func_8001EA44(ent->parts);
    }
}
