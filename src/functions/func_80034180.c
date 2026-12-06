// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_80034180(ScriptCtx* ctx) {
    s32 lo = g_ScriptPc[0];
    s32 hi = g_ScriptPc[1];

    g_ScriptPc += 2;
    g_ScriptPc = ctx->unk4C + (lo | (hi << 8));
    return 1;
}
