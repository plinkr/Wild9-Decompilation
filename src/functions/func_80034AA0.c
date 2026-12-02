// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_80034AA0(ScriptCtx* ctx) {
    s32 id;
    s32 flags;
    s32 slot;
    s32 value;
    s32 param;
    s32 param2;

    id = func_8003BEA8_inline();
    flags = func_8003BF08_inline();
    slot = func_8003BE8C_inline();
    param2 = func_8003BE8C_inline();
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
    if (param2 == 0x80) {
        param2 = 0x7F;
    } else {
        param2 = (ctx->unk8[param2] >> 9) - 1;
    }
    if (value <= 0) {
        value = 1;
    }
    if (flags & 0x10) {
        id = ctx->unk8[id];
    }
    func_80050024(ctx->unk8[flags & 0xF], id, value, param, param2);
    return 1;
}
