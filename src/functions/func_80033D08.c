// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_80033D08(ScriptCtx* ctx) {
    u8 which;
    u8 index;

    D_8007782C_READ8(which);
    D_8007782C_READ8(index);
    func_80033C3C(ctx->unk44, which, ctx->unk8[index]);
    return 1;
}
