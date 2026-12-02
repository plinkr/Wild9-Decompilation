// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

// Reads a little-endian 16-bit value from the D_8007782C stream into the
// halfword at +0x1C2 of the target.
s32 func_80034400(ScriptCtx* ctx) {
    s32 value = func_8003BF24_inline();
    EntityData* target = ctx->unk44->data;

    target->unk190.unk32 = value;
    return 1;
}
