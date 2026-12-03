// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80036784(ScriptCtx* ctx) {
    u32 mask = func_8003BECC_inline();
    u8 set;
    EntityData* data;

    D_8007782C_READ8(set);
    data = ctx->unk44->data;
    if (set) {
        data->unk190.unk0 |= mask;
    } else {
        data->unk190.unk0 &= ~mask;
    }
    return 1;
}
