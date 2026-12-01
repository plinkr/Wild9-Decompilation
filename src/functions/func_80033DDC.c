// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_80033DDC(ScriptCtx* ctx) {
    u8 which;
    s32 value;

    D_8007782C_READ8(which);
    value = func_8003BF24_inline();
    func_80033D58(ctx->unk44, which, value);
    return 1;
}
