// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "text.h"

void func_8002FA0C(ScriptCtx* ctx) {
    ctx->unk8[4] = TextWidth(ctx->unk4C + ctx->unk8[4], ctx->unk8[5]);
}
