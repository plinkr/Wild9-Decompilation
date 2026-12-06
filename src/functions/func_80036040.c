// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

static inline s32 clampIndex(s32 index, s32 count) {
    if (index < 0 || index >= count) {
        index = count - 1;
    }
    return index;
}

// Jump table: `count` offsets from `unk4C` follow, and `unk8[mode & 0x7F]`
// picks one (the last when out of range). Bit 7 of `mode` makes it a call,
// as func_800341B4: `unk60` keeps the address after the table.
s32 func_80036040(ScriptCtx* ctx) {
    u8 count;
    s32 mode;
    s32 index;
    s32 offset;

    count = func_8003BE8C_inline();
    mode = func_8003BE8C_inline();
    index = clampIndex(ctx->unk8[mode & 0x7F], count);
    g_ScriptPc += index * 2;
    offset = func_8003BEA8_inline();
    g_ScriptPc += (count - ++index) * 2;
    if (!(mode & 0x80)) {
        g_ScriptPc = ctx->unk4C + offset;
    } else {
        if (ctx->unk60 != NULL) {
            g_ScriptPc = NULL;
            return 0;
        }
        ctx->unk60 = g_ScriptPc;
        g_ScriptPc = ctx->unk4C + offset;
    }
    return 1;
}
