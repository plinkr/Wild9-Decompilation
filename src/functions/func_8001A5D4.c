// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8001A5D4(Entity* ent, EntityData* data) {
    ent->unk18.t[0] = data->unk2CC.unk20 + data->unk1F8;
    ent->unk18.t[1] = data->unk2CC.unk24 + data->unk218;
    ent->unk18.t[2] = data->unk2CC.unk28 + data->unk238;
}
