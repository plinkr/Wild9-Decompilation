// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

void func_8004D5D0(Entity* ent, EntityData* data, func_80043764_Spot* spot) {
    s32 vel[3];
    EntityData* other;

    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    func_80027B64(1, spot->unk4, vel, data->unk190.unk45 == -1);
    ent = func_80028B98(0x11, 1);
    if (ent != NULL) {
        other = ent->data;
        func_80018A28(&data->unk2CC, &other->unk2CC);
        other->unk2CC.unk20 = spot->unk4[0];
        other->unk2CC.unk24 = spot->unk4[1];
        other->unk2CC.unk28 = spot->unk4[2];
        other->unk190.unk45 = data->unk190.unk45;
        if (other->unk190.unk45 == -1) {
            other->unk190.unk46 = -0x800;
        } else {
            other->unk190.unk46 = 0;
        }
    }
}
