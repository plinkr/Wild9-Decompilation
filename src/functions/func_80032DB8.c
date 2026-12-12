// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80032DB8(ScriptCtx* ctx) {
    s32 value = func_8003BF24_inline();
    EntityData* target = ctx->unk44->data;

    target->animSpeed = value;
    return 1;
}
