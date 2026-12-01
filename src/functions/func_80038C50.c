// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_80038C50(ScriptCtx* ctx) {
    u8 index;

    D_8007782C_READ8(index);
    ctx->unk8[index] = func_8001F7EC(func_8003BF48_inline() + 1);
    return 1;
}
