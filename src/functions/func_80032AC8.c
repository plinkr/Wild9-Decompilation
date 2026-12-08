// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "path.h"

s32 func_80032AC8(ScriptCtx* ctx) {
    EntityTargetUpdate(ctx->unk44->data);
    return 1;
}
