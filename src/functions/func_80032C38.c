// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_80032C38(ScriptCtx* ctx) {
    u8 op;
    s32 value;
    EntityData* data;
    s32 dist;
    s8 result;

    op = func_8003BF08_inline();
    value = func_8003BF24_inline() << 12;
    data = ctx->unk44->data;
    if (data->props.flags & 0x80000) {
        dist = 0;
    } else {
        dist = data->pathState.groundY - data->pathState.y;
    }
    result = 0;
    switch (op) {
    case 0:
        if (!(data->props.flags & 0xC0000)) {
            result = 1;
        }
        break;

    case 1:
        if (data->props.flags & 0xC0000) {
            result = 1;
        }
        break;

    case 4:
        if (dist < value) {
            result = 1;
        }
        break;

    case 5:
        if (dist <= value) {
            result = 1;
        }
        break;

    case 6:
        if (dist > value) {
            result = 1;
        }
        break;

    case 7:
        if (dist >= value) {
            result = 1;
        }
        break;
    }
    if (!result) {
        func_8003BF84_inline();
    }
    return 1;
}
