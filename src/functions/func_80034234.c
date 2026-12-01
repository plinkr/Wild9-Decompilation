// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

// Moves the word at +0x60 into the table slot selected by a stream byte.
s32 func_80034234(ScriptCtx* ctx) {
    s32 index = (s8)*D_8007782C;
    s32 value;

    D_8007782C++;
    value = (s32)ctx->unk60;
    ctx->unk8[index] = value;
    ctx->unk60 = NULL;
    return 1;
}
