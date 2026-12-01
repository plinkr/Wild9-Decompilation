// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"

// Runs the script of `ctx` until a handler returns 0, unless it still has
// frames to wait.
void func_8003BDAC(ScriptCtx* ctx) {
    if (ctx->unk58 > 0 && --ctx->unk58 > 0) {
        return;
    }
    D_8007782C = ctx->pc;
    if (D_8007782C == NULL) {
        return;
    }
    do {
        if (*D_8007782C >= 0xBC) {
            ctx->pc = NULL;
            D_80077558++;
            return;
        }
    } while (D_8006E8C8[*D_8007782C++].handler(ctx) && D_8007782C != NULL);
    ctx->pc = D_8007782C;
}
