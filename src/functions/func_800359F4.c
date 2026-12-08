// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_800359F4(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    s32 product;

    product = data->props.unk24 * func_8003BF24_inline();
    data->props.flags |= 0x10000000;
    data->props.velocity[1].targetSpeed = product >> 8;
    return 1;
}
