// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "path.h"

void func_8004D5D0(Entity* ent, EntityData* data, func_80043764_Spot* spot) {
    s32 vel[3];
    EntityData* other;

    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    func_80027B64(1, spot->unk4, vel, data->props.unk45 == -1);
    ent = func_80028B98(0x11, 1);
    if (ent != NULL) {
        other = ent->data;
        PathStateCopy(&data->pathState, &other->pathState);
        other->pathState.x = spot->unk4[0];
        other->pathState.y = spot->unk4[1];
        other->pathState.z = spot->unk4[2];
        other->props.unk45 = data->props.unk45;
        if (other->props.unk45 == -1) {
            other->props.unk46 = -0x800;
        } else {
            other->props.unk46 = 0;
        }
    }
}
