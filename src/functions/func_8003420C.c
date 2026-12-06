// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_8003420C(ScriptCtx* ctx) {
    u8* saved = ctx->unk60;

    if (saved == NULL) {
        g_ScriptPc = NULL;
        return 0;
    }
    g_ScriptPc = saved;
    ctx->unk60 = NULL;
    return 1;
}
