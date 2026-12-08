// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_8003B9B4(ScriptCtx* ctx) {
    EntityData* target = ctx->unk44->data;
    u8 value = *g_ScriptPc;

    g_ScriptPc++;
    if (target->pathState.surface == value) {
        target->pathState.surface = 0;
    }
    return 1;
}
