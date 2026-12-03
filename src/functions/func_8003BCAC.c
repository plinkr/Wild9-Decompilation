// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_8003BCAC(ScriptCtx* ctx) {
    s32 index;
    s32 mode;
    s32 value1;
    s32 value2;

    index = func_8003BE8C_inline();
    mode = func_8003BE8C_inline();
    value1 = func_8003BE8C_inline();
    value2 = func_8003BE8C_inline();
    if (index & 0x80) {
        value1 = ctx->unk8[value1];
        value2 = ctx->unk8[value2];
    }
    if (mode != 0) {
        func_8001DA70(index & 0x7F, value1, value2);
    } else {
        func_8001DA34(index & 0x7F, value1, value2);
    }
    return 1;
}
