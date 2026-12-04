// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8002E754(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    func_80027E24_Box* box = data->unk3DC;
    Entity* other = data->unk3D8;
    EntityData* otherData = other->data;
    s32 height = box->unk8.max[1] - box->unk8.min[1];
    s32 top = height >> 12;
    s32 y = (other->unk18.t[1] - box->unk8.min[1]) >> 12;
    s32 half = height >> 13;
    s32 speed;

    if (y < half) {
        speed = ((y * -35) / half - 35) << 12;
    } else if (top - (height >> 16) < y &&
               -(otherData->unk190.unk4C[1].unk14 >> 1) < -0x46000) {
        speed = -otherData->unk190.unk4C[1].unk14 >> 1;
    } else {
        speed = -0x46000;
    }
    otherData->unk190.unkAC = 0;
    otherData->unk190.unk4C[1].unkC += speed;
    if (!(otherData->unk190.unk0 & 0x40000)) {
        otherData->unk190.unk44 = 0x1A;
    }
}
