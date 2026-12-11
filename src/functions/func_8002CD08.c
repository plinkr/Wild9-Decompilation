// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "camera.h"

// Command handler (table D_8006E7EC).
void func_8002CD08(ScriptCtx* ctx) {
    // Reading the global first keeps the ROM's load order.
    s32 current = g_QuakeStrength;
    s32 value = ctx->unk8[4];

    if (current < value) {
        g_QuakeStrength = value;
    }
}
