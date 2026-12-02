// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80034264(ScriptCtx* ctx) {
    s32 index = func_8003BF08_inline();

    ctx->unk60 = (u8*)ctx->unk8[index];
    return 1;
}
