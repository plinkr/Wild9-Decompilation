// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_80034DFC(ScriptCtx* ctx) {
    u8 op;
    s32 value;
    EntityData* data;
    s32 cur;
    s32 result;

    op = func_8003BF08_inline();
    value = func_8003BF24_inline();
    data = ctx->unk44->data;
    cur = data->animTime >> 8;
    result = 0;
    switch (op) {
    case 2:
        if (cur == value) {
            result = 1;
        }
        break;

    case 3:
        if (cur != value) {
            result = 1;
        }
        break;

    case 4:
        if (cur < value) {
            result = 1;
        }
        break;

    case 5:
        if (cur <= value) {
            result = 1;
        }
        break;

    case 6:
        if (cur > value) {
            result = 1;
        }
        break;

    case 7:
        if (cur >= value) {
            result = 1;
        }
        break;

    case 8:
        if (data->animFlags & 0x80) {
            result = 1;
        }
        break;

    case 9:
        if (!(data->animFlags & 0x80)) {
            result = 1;
        }
        break;
    }
    if (!result) {
        func_8003BF84_inline();
    }
    return 1;
}
