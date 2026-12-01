// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

// Stores a 16-bit value of the D_8007782C stream in 12-bit fixed point.
s32 func_80033814(ScriptCtx* ctx) {
    s32 value = func_8003BF24_inline();
    EntityData* target = ctx->unk44->data;

    target->unk190.unk8 = value << 12;
    return 1;
}
