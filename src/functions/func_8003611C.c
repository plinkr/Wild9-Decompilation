// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_8003611C(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    u8 which = func_8003BE8C_inline();
    s16 result = 0;

    ent = func_8001BC64(ent, which & 0x7F);
    if (ent != NULL) {
        result = ent->unkC.half[1] == 4;
    }
    if (which & 0x80) {
        result = !result;
    }
    if (!result) {
        func_8003BF84_inline();
    }
    return 1;
}
