// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "rng.h"

void func_8002F7F8(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    s32 value;
    s32 scaled;

    if (ctx->unk8[4] == -1) {
        value = data->props.height;
    } else {
        value = ctx->unk8[5];
    }
    if (data->props.flags & 0xC0000) {
        data->props.rot[0].flags |= 3;
        scaled = (value * 25734) >> 13;
        if (scaled != 0) {
            data->props.rot[0].speed = 32 / scaled;
        } else {
            data->props.rot[0].speed = 32;
        }
        data->props.rot[0].target = data->props.rot[0].speed;
        if (!(data->props.unk4 & 0xC0000)) {
            data->props.rot[0].speed += RngNext() & 0x3F;
        }
        data->props.flags |= 0x400;
    }
}
