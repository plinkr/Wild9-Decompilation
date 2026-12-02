// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_800390CC(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    D_8007782C_READ8(dst);
    D_8007782C_READ8(src);
    ctx->unk8[dst] = D_8006FE08[ctx->unk8[src] & 0xFFF] >> 16;
    return 1;
}
