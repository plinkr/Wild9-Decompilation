// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_8003384C(ScriptCtx* ctx) {
    EntityData* target = ctx->unk44->data;

    target->props.unkC = func_8003BF24_inline();
    target->props.unkE = func_8003BF24_inline();
    return 1;
}
