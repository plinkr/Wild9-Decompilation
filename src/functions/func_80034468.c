// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_80034468(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    s16 value;
    s16 inverse;
    s16 factor;
    s32 x;
    s32 y;
    s32 z;

    factor = func_8003BF24_inline();
    value = (factor * data->unk278) >> 8;
    inverse = 0x10000 / value;
    factor = func_8003BF24_inline();
    x = ((inverse - data->unk27A[0]) * factor) >> 12;
    y = ((value - data->unk27A[1]) * factor) >> 12;
    z = ((inverse - data->unk27A[2]) * factor) >> 12;
    if (x < 0) {
        x = -x;
    }
    if (y < 0) {
        y = -y;
    }
    if (z < 0) {
        z = -z;
    }
    data->unk286[0] = x;
    data->unk280[0] = inverse;
    data->unk280[1] = value;
    data->unk280[2] = inverse;
    data->unk286[1] = y;
    data->unk286[2] = z;
    return 1;
}
