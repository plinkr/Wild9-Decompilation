// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "actor.h"

s32 func_80035130(ScriptCtx* ctx) {
    s32 a = func_8003BF24_inline();
    s32 b = func_8003BF24_inline();

    D_80077760 = ActorCreateAtParent(ctx->unk44, a, b);
    return 1;
}
