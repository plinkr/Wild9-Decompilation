// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80038FA4(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->unk8[dst] <<= ctx->unk8[src];
    return 1;
}
