// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_8003510C(ScriptCtx* ctx) {
    EntityData* target = ctx->unk44->data;

    target->animFlags = func_8003BF08_inline();
    return 1;
}
