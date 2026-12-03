// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_8003B47C(ScriptCtx* ctx) {
    u8 index = *D_8007782C;

    D_8007782C++;
    ctx->unk8[index] = D_8007755C;
    return 1;
}
