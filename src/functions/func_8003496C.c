// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_8003496C(ScriptCtx* ctx) {
    s32 id;
    s32 flags;
    s32 slot;
    s32 value;
    s32 param;
    s32 result;
    s32 mode;

    id = func_8003BEA8_inline();
    flags = func_8003BE8C_inline();
    slot = func_8003BE8C_inline();
    if (flags & 0x80) {
        value = 0x3FFF;
        param = 0x40;
    } else {
        value = func_80034860(ctx);
        param = func_80034920(ctx);
    }
    if (slot != 0x80) {
        value = (value * ctx->unk8[slot]) >> 16;
    }
    mode = 1;
    if (flags & 0x20) {
        mode = 0;
    }
    if (value <= 0 && !(flags & 0x40)) {
        value = 1;
    }
    if (flags & 0x10) {
        id = ctx->unk8[id];
    }
    if (value != 0) {
        result = func_8004F5F4(id, value, param, mode);
    } else {
        result = -1;
    }
    if (!(flags & 0x40)) {
        ctx->unk8[flags & 0xF] = result;
    }
    return 1;
}
