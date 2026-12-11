// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "rng.h"

// Starts a loop at the next instruction: func_80034128 jumps back to it
// while the count lasts (a base plus a random part).
s32 func_800340A8(ScriptCtx* ctx) {
    s16 count = func_8003BEA8_inline();
    u16 range = func_8003BEA8_inline();

    if (range != 0) {
        count += RngBelow(range);
    }
    ctx->unk5A = count;
    ctx->unk5C = g_ScriptPc;
    return 1;
}
