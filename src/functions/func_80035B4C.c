// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

// Reads a little-endian signed 16-bit value from the D_8007782C stream and
// stores it shifted into 12-bit fixed point.
s32 func_80035B4C(ScriptCtx* ctx) {
    s32 lo = D_8007782C[0];
    s32 hi = (s8)D_8007782C[1];
    EntityData* target;

    D_8007782C += 2;
    target = ctx->unk44->data;
    target->unk190.unk18 = (lo | (hi << 8)) << 12;
    return 1;
}
