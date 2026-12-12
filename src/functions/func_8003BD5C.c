// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "text.h"

s32 func_8003BD5C(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->unk8[index] = TextCharFrame(ctx->unk8[index]);
    return 1;
}
