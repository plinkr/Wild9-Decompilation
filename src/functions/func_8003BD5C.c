// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_8003BD5C(ScriptCtx* ctx) {
    u8 index;

    D_8007782C_READ8(index);
    ctx->unk8[index] = func_800257B0(ctx->unk8[index]);
    return 1;
}
