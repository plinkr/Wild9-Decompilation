// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "heap.h"

ScriptCtx* func_8004AF38(EntityData* data) {
    ScriptCtx* ctx;
    ScriptCtx* head;

    ctx = HeapAlloc(0x64);
    if (ctx != NULL) {
        func_8004AEE0(ctx);
        head = data->unk15C;
        if (head != NULL) {
            head->prev = ctx;
        }
        ctx->prev = NULL;
        ctx->next = data->unk15C;
        data->unk15C = ctx;
    }
    return ctx;
}
