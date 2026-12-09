// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "heap.h"

void func_8004AFA8(EntityData* data, ScriptCtx* ctx) {
    ScriptCtx* prev;
    ScriptCtx* next;

    prev = ctx->prev;
    if (prev != NULL) {
        prev->next = ctx->next;
    }
    next = ctx->next;
    if (next != NULL) {
        next->prev = ctx->prev;
    }
    if (data->unk15C == ctx) {
        data->unk15C = ctx->next;
    }
    HeapFree(ctx);
}
