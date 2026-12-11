// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "rng.h"

// Waits a random number of frames, between the two bytes that follow.
s32 func_800358D0(ScriptCtx* ctx) {
    u8 min;
    u8 max;

    SCRIPT_READ8(min);
    SCRIPT_READ8(max);
    ctx->unk58 = RngRange(min, max + 1);
    return 0;
}
