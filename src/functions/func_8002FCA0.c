// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8002FCA0(ScriptCtx* ctx) {
    s32 value;
    s32 offset;
    s32 angle;
    EntityData* data = ctx->unk44->data;
    EntityData* targetData = data->unk3B4.unk0->data;
    s32 radius = targetData->unk160[0];

    switch (ctx->unk8[4]) {
    case 0:
        offset = data->unk3B4.unk10;
        ctx->unk8[4] =
            (func_80022870(
                 data->unk2CC.unk24 - targetData->unk2CC.unk24, ABS(offset)) >>
             12) < radius;
        break;
    case 1:
        value = data->unk3B4.unk10;
        if (data->unk3B4.unk18 == 1) {
            value = -value;
        }
        angle = func_800228AC(
                    data->unk2CC.unk24 - targetData->unk2CC.unk24, value) -
                targetData->unk190.unkBE[0].unk2;
        ctx->unk8[4] = angle;
        break;
    case 2:
        angle = ctx->unk8[5] + targetData->unk190.unkBE[0].unk2;
        value = (s16)D_8006FE08[angle & 0xFFF] * radius;
        func_80018A28(&targetData->unk2CC, &data->unk2CC);
        func_80017F00(&data->unk2CC, value, 0);
        data->unk2CC.unk24 = (D_8006FE08[angle & 0xFFF] >> 16) * radius +
                             targetData->unk2CC.unk24;
        break;
    }
}
