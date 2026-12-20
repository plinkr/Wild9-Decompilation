// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "script.h"

// Runs the object's three scripts, then its script list, dropping the
// scripts that ended.
void func_8004B070(EntityData* data) {
    ScriptCtx* ctx;
    ScriptCtx* next;

    ScriptThreadRun(&data->mainThread);
    ScriptThreadRun(&data->unk94);
    ScriptThreadRun(&data->unk30);
    for (ctx = data->unk15C; ctx != NULL; ctx = next) {
        ScriptThreadRun(ctx);
        next = ctx->next;
        if (ctx->pc == NULL) {
            func_8004AFA8(data, ctx);
        }
    }
}
