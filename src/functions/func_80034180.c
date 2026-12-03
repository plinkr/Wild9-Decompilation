// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_80034180(ScriptCtx* ctx) {
    s32 lo = D_8007782C[0];
    s32 hi = D_8007782C[1];

    D_8007782C += 2;
    D_8007782C = ctx->unk4C + (lo | (hi << 8));
    return 1;
}
