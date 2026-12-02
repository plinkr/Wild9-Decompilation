// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_80034334(ScriptCtx* ctx) {
    s32 value = func_8003BF24_inline();
    s32 max = func_8003BF24_inline();
    EntityData* data = ctx->unk44->data;

    if (max != value) {
        value = func_8001F820(value, max);
    }
    value *= data->unk190.unk20 >> 8;
    if (value < data->unk190.unk4C[1].unk0) {
        data->unk190.unk4C[1].unk0 = value;
    }
    return 1;
}
