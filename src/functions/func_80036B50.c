// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_80036B50(ScriptCtx* ctx) {
    u16 var_v0;
    u8 temp_v1;
    EntityData* data;

    temp_v1 = *D_8007782C;
    D_8007782C += 1;
    data = ctx->unk44->data;
    if (temp_v1 & 0xFF) {
        var_v0 = data->unk4.half[0] & 0xFFFB;
    } else {
        var_v0 = data->unk4.half[0] | 4;
    }
    data->unk4.half[0] = var_v0;
    return 1;
}
