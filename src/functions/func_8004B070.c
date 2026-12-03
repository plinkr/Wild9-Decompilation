// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// Runs the object's three scripts, then its script list, dropping the
// scripts that ended.
void func_8004B070(EntityData* data) {
    ScriptCtx* ctx;
    ScriptCtx* next;

    func_8003BDAC(&data->unkF8);
    func_8003BDAC(&data->unk94);
    func_8003BDAC(&data->unk30);
    for (ctx = data->unk15C; ctx != NULL; ctx = next) {
        func_8003BDAC(ctx);
        next = ctx->next;
        if (ctx->pc == NULL) {
            func_8004AFA8(data, ctx);
        }
    }
}
