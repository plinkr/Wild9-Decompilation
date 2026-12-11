// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "camera.h"
#include "rng.h"

void func_8002D19C(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    s32 angle;
    s32 speed;
    s32 divisor;
    s32 value;

    if (!(data->props.flags & 0xC0000)) {
        return;
    }
    if (data->props.flags & 0x40000) {
        if (data->pathState.slope > 0x800) {
            angle = data->pathState.slope - 0x1000;
        } else {
            angle = data->pathState.slope;
        }
    } else {
        angle = 0;
    }
    speed = (angle * data->props.unk8) >> 9;
    if (g_CameraData->roll != 0) {
        speed += func_80024300(g_CameraData->roll, data->props.unk8, 7);
        data->props.flags |= 0x8000000;
        if (data->props.unk45 == 1) {
            data->props.velocity[0].targetSpeed = speed;
        } else {
            data->props.velocity[0].targetSpeed = -speed;
        }
    } else if (speed < -0x13FFF || speed > 0x13FFF) {
        data->props.flags |= 0x8000000;
        if (data->props.unk45 == 1) {
            data->props.velocity[0].targetSpeed = speed;
        } else {
            data->props.velocity[0].targetSpeed = -speed;
        }
    } else {
        data->props.flags &= ~0x8000000;
    }
    divisor = (data->props.height * 12867) >> 12;
    value = data->props.velocity[0].speed / divisor;
    data->props.rot[0].flags |= 1;
    data->props.rot[0].speed = value;
    data->props.rot[0].target = value;
    if (!(data->props.unk4 & 0xC0000)) {
        data->props.rot[0].speed += RngNext() & 0x3F;
    }
}
