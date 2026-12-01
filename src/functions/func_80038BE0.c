// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_80038BE0(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    D_8007782C_READ8(dst);
    D_8007782C_READ8(src);
    ctx->unk8[dst] = func_8001F7EC(ctx->unk8[src] + 1);
    return 1;
}
