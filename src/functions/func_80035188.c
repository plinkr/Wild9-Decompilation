// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80035188(ScriptCtx* ctx) {
    s8 mode;
    EntityData* data;

    D_8007782C_READ8(mode);
    data = ctx->unk44->data;
    data->unk4.half[0] |= D_8006EEA8[mode];
    return mode == 2;
}
