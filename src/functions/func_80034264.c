// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

// Copies the table slot selected by a stream byte into +0x60.
s32 func_80034264(ScriptCtx* ctx) {
    s32 index = (s8)*D_8007782C;
    s32 value = ctx->unk8[index];

    D_8007782C++;
    ctx->unk60 = (u8*)value;
    return 1;
}
