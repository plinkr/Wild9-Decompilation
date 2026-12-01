// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

// Reads a little-endian 16-bit value from the D_8007782C stream into the
// halfword at +0x1C8 of the target.
s32 func_8003482C(ScriptCtx* ctx) {
    s32 lo = D_8007782C[0];
    s32 hi = (s8)D_8007782C[1];
    EntityData* target;

    D_8007782C += 2;
    target = ctx->unk44->data;
    target->unk190.unk38 = lo | (hi << 8);
    return 1;
}
