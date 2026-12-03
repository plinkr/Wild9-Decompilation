// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80034DA8(ScriptCtx* ctx) {
    s32 mode = func_8003BF08_inline();
    s32 value;
    EntityData* data;

    value = func_8003BF24_inline();
    data = ctx->unk44->data;
    data->unk190.unkB2 = value;
    data->unk190.unk0 = (data->unk190.unk0 & ~3) | mode;
    return 1;
}
