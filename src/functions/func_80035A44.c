// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80035A44(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    s32 product;
    s32 value;

    product = data->props.unk24 * func_8003BF24_inline();
    data->props.flags |= 0x10000000;
    value = product >> 8;
    data->props.velocity[1].targetSpeed = value;
    data->props.velocity[1].speed = value;
    return 1;
}
