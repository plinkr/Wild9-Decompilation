// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"
#include "world.h"

Entity* func_80039B08(void) {
    Entity* ent;
    EntityData* data;

    D_800778A8 &= ~4;
    if (D_80077664 != NULL) {
        ent = D_80077664;
    } else if (D_80077864 != NULL &&
               (data = D_80077864->data, data->props.unk3A & 0x10)) {
        D_800778A8 |= 4;
        ent = g_PlayerEntity;
    } else {
        ent = g_PlayerEntity;
    }
    return ent;
}
