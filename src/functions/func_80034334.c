// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "rng.h"

s32 func_80034334(ScriptCtx* ctx) {
    s32 value = func_8003BF24_inline();
    s32 max = func_8003BF24_inline();
    EntityData* data = ctx->unk44->data;

    if (max != value) {
        value = RngRange(value, max);
    }
    value *= data->props.unk20 >> 8;
    if (value < data->props.velocity[1].speed) {
        data->props.velocity[1].speed = value;
    }
    return 1;
}
