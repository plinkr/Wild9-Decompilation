// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80039364(ScriptCtx* ctx) {
    s32 src = func_8003BE8C_inline();
    s32 dst = func_8003BE8C_inline();

    ctx->unk8[dst] = ctx->unk4C[ctx->unk8[src]];
    return 1;
}
