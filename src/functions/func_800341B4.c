// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

// Calls the subroutine at an offset from `unk4C`; `unk60` keeps the return
// address, so calls do not nest.
s32 func_800341B4(ScriptCtx* ctx) {
    u16 offset;

    if (ctx->unk60 != NULL) {
        D_8007782C = NULL;
        return 0;
    }
    offset = func_8003BEA8_inline();
    ctx->unk60 = D_8007782C;
    D_8007782C = ctx->unk4C + offset;
    return 1;
}
