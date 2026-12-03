// SPDX-License-Identifier: AGPL-3.0-or-later

#include "decomp.h"
#include "globals.h"

void func_80033C3C(Entity* ent, u8 which, s16 value) {
    EntityData* data = ent->data;
    func_80016A9C_Rec* axis;

    switch (which) {
    case 1:
        axis = &data->unk190.unkBE[0];
        break;
    case 2:
        axis = &data->unk190.unkBE[1];
        break;
    case 4:
        axis = &data->unk190.unkBE[2];
        break;
    default:
        D_80077558++;
        return;
    }
    axis->unk4 = value;
    axis->unk2 = value;
    axis->unk0 &= ~1;
}
