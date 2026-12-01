// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_800391B4(ScriptCtx* ctx) {
    u8 a;
    u8 op;
    u8 b;

    D_8007782C_READ8(a);
    D_8007782C_READ8(op);
    D_8007782C_READ8(b);
    if (func_80037DD4(ctx->unk8[a], op, ctx->unk8[b]) == 0) {
        func_8003BF84_inline();
    }
    return 1;
}
