// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8001A5D4(Entity* ent, EntityData* data) {
    ent->unk18.t[0] = data->unk2CC.unk20 + data->props.velocity[0].unk1C;
    ent->unk18.t[1] = data->unk2CC.unk24 + data->props.velocity[1].unk1C;
    ent->unk18.t[2] = data->unk2CC.unk28 + data->props.velocity[2].unk1C;
}
