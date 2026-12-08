// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Takes an object from the free list D_80077A20 and gives its data block the
// next nonzero id.
Entity* func_80028A38(void) {
    Entity* ent = D_80077A20;
    EntityData* data;

    if (ent != NULL) {
        data = ent->data;
        D_80077A20 = ent->next;
        data->unk0 = D_80077A90;
        D_80077A90++;
        if (D_80077A90 == 0) {
            D_80077A90 = 1;
        }
        data->unk3E4 = NULL;
        data->unk15C = NULL;
        data->unk400 = NULL;
        ent->sprite = NULL;
        ent->parts = NULL;
    }
    return ent;
}
