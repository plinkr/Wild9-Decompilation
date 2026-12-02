// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_80034578(ScriptCtx* ctx) {
    EntityData* data;
    u8 mask;
    s16 value;
    s16 factor;
    s16 prev[3];
    s16 delta;
    s32 i;

    mask = func_8003BE8C_inline();
    data = ctx->unk44->data;
    value = (func_8003BF24_inline() * data->unk278) >> 8;
    factor = func_8003BF24_inline();
    if (factor != 0) {
        prev[0] = data->unk27A[0];
        prev[1] = data->unk27A[1];
        prev[2] = data->unk27A[2];
    } else {
        prev[0] = value;
        prev[1] = value;
        prev[2] = value;
    }
    for (i = 0; i < 3; i++) {
        if ((mask >> i) & 1) {
            delta = ((value - data->unk27A[i]) * factor) >> 12;
            if (delta < 0) {
                delta = -delta;
            }
            data->unk286[i] = delta;
            data->unk280[i] = value;
            data->unk27A[i] = prev[i];
        }
    }
    return 1;
}
