// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "decomp.h"

void func_80018474(Entity* ent) {
    EntityData* data = ent->data;
    Entity* other;

    if (data->props.flags & 0x80) {
        if ((data->props.flags & 0x4000) &&
            (other = func_8001BC64(ent, 1)) != NULL) {
            func_8001BD14(other, ent, 0);
        } else {
            func_80018138(ent, data);
        }
    }
    ent->unk18.t[0] = data->unk2CC.unk20 + data->props.velocity[0].unk1C;
    ent->unk18.t[1] = data->unk2CC.unk24 + data->props.velocity[1].unk1C;
    ent->unk18.t[2] = data->unk2CC.unk28 + data->props.velocity[2].unk1C;
    data->props.velocity[0].unkC = 0;
    data->props.velocity[1].unkC = 0;
    data->props.velocity[2].unkC = 0;
    data->props.velocity[0].unk10 = 0;
    data->props.velocity[1].unk10 = 0;
    data->props.velocity[2].unk10 = 0;
    data->props.flags &= 0x383FFFEF;
}
