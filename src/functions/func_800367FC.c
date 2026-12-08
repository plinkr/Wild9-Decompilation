// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_800367FC(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    u8 expect;
    u8 value;

    SCRIPT_READ8(expect);
    SCRIPT_READ8(value);
    if ((value == data->pathState.surface) != expect) {
        func_8003BF84_inline();
    }
    return 1;
}
