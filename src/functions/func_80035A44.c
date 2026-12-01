// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_80035A44(ScriptCtx* ctx) {
    s32 product;
    s32 temp_v0;
    EntityData* data;

    data = ctx->unk44->data;
    product = data->unk190.unk24 * (D_8007782C[0] | ((s8)D_8007782C[1] << 8));
    D_8007782C += 2;
    data->unk190.unk0 = (s32)(data->unk190.unk0 | 0x10000000);
    temp_v0 = product >> 8;
    data->unk200 = temp_v0;
    data->unk1FC = temp_v0;
    return 1;
}
