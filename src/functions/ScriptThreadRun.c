// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"

// Runs the script of `ctx` until a handler returns 0, unless it still has
// frames to wait.
void ScriptThreadRun(ScriptCtx* ctx) {
    if (ctx->unk58 > 0 && --ctx->unk58 > 0) {
        return;
    }
    g_ScriptPc = ctx->pc;
    if (g_ScriptPc == NULL) {
        return;
    }
    do {
        if (*g_ScriptPc >= 0xBC) {
            ctx->pc = NULL;
            g_ErrorCount++;
            return;
        }
    } while (D_8006E8C8[*g_ScriptPc++].handler(ctx) && g_ScriptPc != NULL);
    ctx->pc = g_ScriptPc;
}
