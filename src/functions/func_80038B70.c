// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

// Negates the table slot selected by a byte of the D_8007782C stream.
s32 func_80038B70(ScriptCtx* ctx) {
    u8 index;

    D_8007782C_READ8(index);
    ctx->unk8[index] = -ctx->unk8[index];
    return 1;
}
