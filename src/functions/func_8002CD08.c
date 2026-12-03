// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

// Command handler (table D_8006E7EC).
void func_8002CD08(ScriptCtx* ctx) {
    // Reading the global first keeps the ROM's load order.
    s32 current = D_800778C8;
    s32 value = ctx->unk8[4];

    if (current < value) {
        D_800778C8 = value;
    }
}
