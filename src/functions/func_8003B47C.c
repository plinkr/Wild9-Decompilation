// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "frame.h"

s32 func_8003B47C(ScriptCtx* ctx) {
    u8 index = *g_ScriptPc;

    g_ScriptPc++;
    ctx->unk8[index] = g_LogicFrameCount;
    return 1;
}
