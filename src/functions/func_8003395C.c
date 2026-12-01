// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

// Passes a 16-bit value of the D_8007782C stream to func_80033908 for the
// block at +0x190 of the target.
s32 func_8003395C(ScriptCtx* ctx) {
    s32 value = func_8003BF24_inline();
    EntityData* target = ctx->unk44->data;

    func_80033908(&target->unk190, value);
    return 1;
}
