// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80038FF4(ScriptCtx* ctx) {
    u8 index;

    D_8007782C_READ8(index);
    ctx->unk8[index] <<= func_8003BECC_inline();
    return 1;
}
