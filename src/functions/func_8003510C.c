// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

// Reads a signed byte from the D_8007782C stream into the byte at +0x1C of
// the target.
s32 func_8003510C(ScriptCtx* ctx) {
    EntityData* target = ctx->unk44->data;
    s32 value = (s8)*D_8007782C++;

    target->unk1C = value;
    return 1;
}
