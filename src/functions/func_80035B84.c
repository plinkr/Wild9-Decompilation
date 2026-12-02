// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

// Reads a little-endian signed 16-bit value from the D_8007782C stream and
// stores it shifted into 12-bit fixed point.
s32 func_80035B84(ScriptCtx* ctx) {
    s32 value = func_8003BF24_inline();
    EntityData* target = ctx->unk44->data;

    target->unk190.unk1C = value << 12;
    return 1;
}
