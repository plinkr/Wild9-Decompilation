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
    value = (factor * data->unk190.unkE8) >> 8;
    inverse = 0x10000 / value;
    factor = func_8003BF24_inline();
    x = ((inverse - data->unk190.unkEA[0]) * factor) >> 12;
    y = ((value - data->unk190.unkEA[1]) * factor) >> 12;
    z = ((inverse - data->unk190.unkEA[2]) * factor) >> 12;
    if (x < 0) {
        x = -x;
    }
    if (y < 0) {
        y = -y;
    }
    if (z < 0) {
        z = -z;
    }
    data->unk190.unkF6[0] = x;
    data->unk190.unkF0[0] = inverse;
    data->unk190.unkF0[1] = value;
    data->unk190.unkF0[2] = inverse;
    data->unk190.unkF6[1] = y;
    data->unk190.unkF6[2] = z;
    return 1;
}
