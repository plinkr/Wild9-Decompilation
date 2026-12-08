// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_80032AF4(ScriptCtx* ctx) {
    u8 op;
    s32 value;
    EntityData* data;
    s8 result = 0;

    op = func_8003BF08_inline();
    value = func_8003BF24_inline() << 12;
    data = ctx->unk44->data;
    switch (op) {
    case 4:
        if (data->target.distance < value) {
            result = 1;
        }
        break;

    case 5:
        if (data->target.distance <= value) {
            result = 1;
        }
        break;

    case 6:
        if (data->target.distance > value) {
            result = 1;
        }
        break;

    case 7:
        if (data->target.distance >= value) {
            result = 1;
        }
        break;

    default:
        return 1;
    }
    if (!result) {
        func_8003BF84_inline();
    }
    return 1;
}
