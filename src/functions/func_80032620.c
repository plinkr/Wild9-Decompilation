// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_80032620(ScriptCtx* ctx) {
    Entity* ent;

    ent = ctx->unk44;
    ctx->unk8[5] = func_80054DF0(ctx->unk8[4], ent, ent->data);
}
