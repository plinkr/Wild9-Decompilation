// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

Entity* func_8001BC64(Entity* ent, s32 which) {
    EntityData* data = ent->data;
    EntityData* targetData;

    switch (which) {
    case 0:
        break;
    case 1:
        ent = data->unk3B4.unk0;
        if (ent != NULL) {
            targetData = ent->data;
            if (targetData->unk0 != data->unk3B4.unk8) {
                ent = NULL;
            }
        }
        break;
    case 2:
        ent = data->unk3D8;
        break;
    case 3:
        ent = data->unk3D0;
        break;
    case 4:
        ent = data->unk3D4;
        break;
    case 5:
        ent = D_80077760;
        break;
    case 6:
        ent = D_80077938;
        break;
    default:
        ent = NULL;
        break;
    }
    return ent;
}
