// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

// Waits a random number of frames, between the two bytes that follow.
s32 func_800358D0(ScriptCtx* ctx) {
    u8 min;
    u8 max;

    D_8007782C_READ8(min);
    D_8007782C_READ8(max);
    ctx->unk58 = func_8001F820(min, max + 1);
    return 0;
}
