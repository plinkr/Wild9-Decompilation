// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_8003B9E8(ScriptCtx* ctx) {
    u8 index;

    D_8007782C_READ8(index);
    D_8007B350.vars.unk14 = ctx->unk8[index];
    func_8001D418();
    return 1;
}
