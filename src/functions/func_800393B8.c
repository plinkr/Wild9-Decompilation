// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_800393B8(ScriptCtx* ctx) {
    u8 mode;
    u16 offset;
    EntityData* data;
    ScriptCtx* child;
    u8 result;

    D_8007782C_READ8(mode);
    offset = func_8003BEA8_inline();
    data = ctx->unk44->data;
    result = 1;
    switch (mode) {
    case 0:
        child = func_8004AF38(data);
        if (child != NULL) {
            func_8004AEFC(ctx, child);
            child->pc = ctx->unk4C + offset;
        }
        break;
    case 1:
        D_8007782C = NULL;
        result = 0;
        break;
    }
    return result;
}
