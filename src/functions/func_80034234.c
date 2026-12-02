// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

// Saves the return address of a subroutine call in a slot.
s32 func_80034234(ScriptCtx* ctx) {
    s32 index = func_8003BF08_inline();

    ctx->unk8[index] = (s32)ctx->unk60;
    ctx->unk60 = NULL;
    return 1;
}
