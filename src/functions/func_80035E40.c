// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

// Runs the D_8006FC94 command whose index follows in the stream.
s32 func_80035E40(ScriptCtx* ctx) {
    func_8004AE80(ctx, func_8003BEA8_inline());
    return 1;
}
