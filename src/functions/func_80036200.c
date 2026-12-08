// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "world.h"

s32 func_80036200(ScriptCtx* ctx) {
    s32 which = func_8003BE8C_inline();
    s16 found = ScriptSelectEntity(ctx->unk44, which & 0x7F) != NULL;

    if (which & 0x80) {
        found ^= 1;
    }
    if (!found) {
        func_8003BF84_inline();
    }
    return 1;
}
