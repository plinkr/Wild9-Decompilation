// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8002E534(ScriptCtx* ctx) {
    s32 pos[3][3];
    EntityData* data = ctx->unk44->data;
    EntityData* otherData = data->unk3D8->data;
    func_80027E24_Box* otherBox = otherData->unk3DC;
    func_80027E24_Box* box = data->unk3DC;
    s32 value;

    pos[0][0] = (otherBox->unk8.min[0] + otherBox->unk8.max[0]) >> 13;
    pos[0][2] = (otherBox->unk8.min[2] + otherBox->unk8.max[2]) >> 13;
    pos[1][0] = (box->unk8.min[0] + box->unk8.max[0]) >> 13;
    pos[1][2] = (box->unk8.min[2] + box->unk8.max[2]) >> 13;
    pos[2][0] = pos[0][0] - pos[1][0];
    pos[2][2] = pos[0][2] - pos[1][2];
    value = func_80022870(pos[2][0], pos[2][2]);
    if ((box->unk8.max[0] >> 12) - pos[1][0] - 500 < value) {
        otherData->props.velocity[0].speed = -pos[2][0] << 8;
        otherData->props.velocity[2].speed = -pos[2][2] << 8;
    }
}
