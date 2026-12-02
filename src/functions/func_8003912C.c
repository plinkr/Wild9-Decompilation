// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_8003912C(ScriptCtx* ctx) {
    u8 dst;
    s32 a;
    s32 b;

    D_8007782C_READ8(dst);
    a = ctx->unk8[func_8003BE8C_inline()];
    b = ctx->unk8[func_8003BE8C_inline()];
    ctx->unk8[dst] = func_800228AC(a, b);
    return 1;
}
