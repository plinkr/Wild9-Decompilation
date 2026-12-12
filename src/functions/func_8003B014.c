// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "path.h"

s32 func_8003B014(ScriptCtx* ctx) {
    s32 mode;
    s32 step;
    EntityData* data;
    EntityData* other;
    s32 angle;
    EntityTarget res;

    mode = func_8003BE8C_inline();
    step = func_8003BE8C_inline();
    step = ctx->unk8[step];
    data = ctx->unk44->data;
    if (data->pathState.paths == 0 || !(data->props.unk11C & 1)) {
        return 1;
    }
    other = data->props.unk120->data;
    if (mode == 1) {
        step = 10 - step;
    }
    if (step < 0) {
        data->pathState.y =
            other->pathState.y - (other->pathState.height << 12) +
            (data->pathState.height << 12);
    } else {
        data->pathState.y =
            other->pathState.y - (other->pathState.height << 12) +
            ((data->pathState.height * step / 10) << 12);
    }
    angle = PathStateMeasure(&data->pathState, &other->pathState, &res);
    if (res.side == -1) {
        angle = -angle;
    }
    if (data->props.unk128 == -1) {
        angle += (other->props.width + data->props.width) << 11;
        if (step >= 0 && step < 6) {
            angle -= (data->props.width << 12) * (5 - step) / 5;
        }
    } else {
        angle -= (other->props.width + data->props.width) << 11;
        if (step >= 0 && step < 6) {
            angle += (data->props.width << 12) * (5 - step) / 5;
        }
    }
    PathMove(&data->pathState, angle, data->props.width);
    data->props.velocity[0].speed = other->props.velocity[0].speed;
    data->props.velocity[1].speed = other->props.velocity[1].speed;
    data->props.velocity[2].speed = other->props.velocity[2].speed;
    data->props.velocity[0].targetSpeed = other->props.velocity[0].targetSpeed;
    data->props.velocity[1].targetSpeed = other->props.velocity[1].targetSpeed;
    data->props.velocity[2].targetSpeed = other->props.velocity[2].targetSpeed;
    data->props.velocity[0].unkC = 0;
    data->props.velocity[1].unkC = 0;
    data->props.velocity[2].unkC = 0;
    data->props.unkAC = 0;
    return 1;
}
