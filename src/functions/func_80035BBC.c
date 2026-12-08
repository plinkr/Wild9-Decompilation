// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80035BBC(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    u8 expect = func_8003BE8C_inline();
    s32 value = func_8003BE8C_inline();
    s32 found = 0;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (value == data->pathState.pathFlags[i]) {
            found = 1;
            break;
        }
    }
    if (found != expect) {
        func_8003BF84_inline();
    }
    return 1;
}
