// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "path.h"

s32 func_800352E8(ScriptCtx* ctx) {
    s32 mode;
    s32 value;
    EntityData* data;
    s32 delta;

    mode = func_8003BE8C_inline();
    value = func_8003BE8C_inline();
    value = ctx->unk8[value];
    data = ctx->unk44->data;
    if (data->pathState.paths == 0 || data->props.unk110.unk0 == 0xFFFF) {
        return 1;
    }
    PathPlace(&data->pathState, data->props.unk110.unk0,
              data->props.unk110.unk2, data->props.unk110.unk4);
    if (mode == 1) {
        value = 10 - value;
    }
    if (value < 0) {
        data->pathState.y =
            data->props.unk110.unk8 + (data->pathState.height << 12);
    } else {
        data->pathState.y = data->props.unk110.unk8 +
                            ((data->pathState.height * value / 10) << 12);
    }
    delta = 0;
    if (data->props.unk110.unk6 == -1) {
        if (value >= 0 && value <= 5) {
            delta = (-(data->props.width << 12) * (5 - value)) / 5;
        }
    } else if (value >= 0 && value <= 5) {
        delta = ((data->props.width << 12) * (5 - value)) / 5;
    }
    if (delta != 0) {
        PathMove(&data->pathState, delta, data->props.width);
    }
    data->props.velocity[0].speed = 0;
    data->props.velocity[1].speed = 0;
    data->props.velocity[2].speed = 0;
    data->props.velocity[0].targetSpeed = 0;
    data->props.velocity[1].targetSpeed = 0;
    data->props.velocity[2].targetSpeed = 0;
    data->props.velocity[0].unkC = 0;
    data->props.velocity[1].unkC = 0;
    data->props.velocity[2].unkC = 0;
    data->props.unkAC = 0;
    return 1;
}
