// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "path.h"

void func_8002FCA0(ScriptCtx* ctx) {
    s32 value;
    s32 offset;
    s32 angle;
    EntityData* data = ctx->unk44->data;
    EntityData* targetData = data->target.entity->data;
    s32 radius = targetData->unk160[0];

    switch (ctx->unk8[4]) {
    case 0:
        offset = data->target.distance;
        ctx->unk8[4] =
            (ApproxDist2d(
                 data->pathState.y - targetData->pathState.y, ABS(offset)) >>
             12) < radius;
        break;
    case 1:
        value = data->target.distance;
        if (data->target.side == 1) {
            value = -value;
        }
        angle = Atan2(data->pathState.y - targetData->pathState.y, value) -
                targetData->props.rot[0].angle;
        ctx->unk8[4] = angle;
        break;
    case 2:
        angle = ctx->unk8[5] + targetData->props.rot[0].angle;
        value = (s16)D_8006FE08[angle & 0xFFF] * radius;
        PathStateCopy(&targetData->pathState, &data->pathState);
        PathMove(&data->pathState, value, 0);
        data->pathState.y = (D_8006FE08[angle & 0xFFF] >> 16) * radius +
                            targetData->pathState.y;
        break;
    }
}
