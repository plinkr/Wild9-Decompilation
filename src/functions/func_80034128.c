// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

// Loops back to `unk5C` while the `unk5A` count lasts.
s32 func_80034128(ScriptCtx* ctx) {
    if (ctx->unk5C == NULL) {
        D_8007782C = NULL;
        return 0;
    }
    if (--ctx->unk5A != 0) {
        D_8007782C = ctx->unk5C;
    } else {
        ctx->unk5C = NULL;
    }
    return 1;
}
