// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

// Reads a byte from the D_8007782C stream into the halfword at +0x58.
s32 func_800358AC(ScriptCtx* ctx) {
    u8 value = *D_8007782C;

    D_8007782C++;
    ctx->unk58 = value;
    return 0;
}
