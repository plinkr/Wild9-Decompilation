// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

// Clears the byte at +0x305 of the target if it equals the stream byte.
s32 func_8003B9B4(ScriptCtx* ctx) {
    EntityData* target = ctx->unk44->data;
    u8 value = *D_8007782C;

    D_8007782C++;
    if (target->unk2CC.unk39 == value) {
        target->unk2CC.unk39 = 0;
    }
    return 1;
}
