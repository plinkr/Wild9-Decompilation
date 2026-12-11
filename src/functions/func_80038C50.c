// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "rng.h"

s32 func_80038C50(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->unk8[index] = RngBelow(func_8003BF48_inline() + 1);
    return 1;
}
