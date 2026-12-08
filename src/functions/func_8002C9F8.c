// SPDX-License-Identifier: AGPL-3.0-or-later

#include "decomp.h"

void func_8002C9F8(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;

    if (!(data->props.flags & 0x1000000)) {
        data->props.rot[2].target = 0;
    }
    data->props.rot[2].flags |= 4;
    if (data->props.rot[2].angle < -0x200) {
        data->props.rot[2].angle = -0x200;
        data->props.rot[2].speed = -data->props.rot[2].speed >> 1;
    } else if (data->props.rot[2].angle > 0x200) {
        data->props.rot[2].angle = 0x200;
        data->props.rot[2].speed = -data->props.rot[2].speed >> 1;
    }
    data->props.rot[2].accel = 1;
    data->props.rot[2].maxSpeed = 0x20;
    data->props.rot[2].damping = 0xCCC;
    data->props.rot[2].flags &= ~1;
}
