// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8002D888(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    Entity* first = func_8001BC64(ent, ctx->unk8[4]);
    Entity* second = func_8001BC64(ent, ctx->unk8[5]);

    if (first != NULL && second != NULL) {
        func_8001BD14(first, second, 0);
    }
}
