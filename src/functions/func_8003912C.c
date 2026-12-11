// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "camera.h"
#include "script.h"

s32 func_8003912C(ScriptCtx* ctx) {
    u8 dst;
    s32 a;
    s32 b;

    SCRIPT_READ8(dst);
    a = ctx->unk8[func_8003BE8C_inline()];
    b = ctx->unk8[func_8003BE8C_inline()];
    ctx->unk8[dst] = Atan2(a, b);
    return 1;
}
