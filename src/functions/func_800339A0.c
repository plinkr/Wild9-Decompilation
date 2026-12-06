// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_800339A0(ScriptCtx* ctx) {
    u8 index = *g_ScriptPc;
    EntityData* target;

    g_ScriptPc++;
    target = ctx->unk44->data;
    func_80033908(&target->unk190, ctx->unk8[index]);
    return 1;
}
