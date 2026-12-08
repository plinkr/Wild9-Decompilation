// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80033534(ScriptCtx* ctx) {
    s32 index = func_8003BE8C_inline();
    EntityData* data = ctx->unk44->data;
    s32 value;

    if (data->props.flags & 0x40000) {
        if (data->props.unk45 == -1) {
            value = -data->pathState.slope & 0xFFF;
        } else {
            value = data->pathState.slope & 0xFFF;
        }
    } else {
        value = 0;
    }
    ctx->unk8[index] = value;
    return 1;
}
