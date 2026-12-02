// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

// Reads a little-endian 16-bit value from the D_8007782C stream into the
// halfword at +0x1C0 of the target.
s32 func_800343CC(ScriptCtx* ctx) {
    s32 value = func_8003BF24_inline();
    EntityData* target = ctx->unk44->data;

    target->unk190.unk30 = value;
    return 1;
}
