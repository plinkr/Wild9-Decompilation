// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

s32 func_80034128(ScriptCtx* ctx) {
    if (ctx->unk5C == NULL) {
        g_ScriptPc = NULL;
        return 0;
    }
    if (--ctx->unk5A != 0) {
        g_ScriptPc = ctx->unk5C;
    } else {
        ctx->unk5C = NULL;
    }
    return 1;
}
