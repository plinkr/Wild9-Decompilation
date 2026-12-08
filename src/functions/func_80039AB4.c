// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "world.h"

s32 func_80039AB4(ScriptCtx* ctx) {
    s32 value = func_8003BF24_inline();
    u8 which;

    D_80077668 = value;
    SCRIPT_READ8(which);
    D_80077664 = ScriptSelectEntity(ctx->unk44, which);
    return 1;
}
