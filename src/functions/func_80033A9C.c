// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_80033A9C(ScriptCtx* ctx) {
    s32 product;
    EntityData* data;

    data = ctx->unk44->data;
    product = data->unk190.unk8 * (D_8007782C[0] | ((s8)D_8007782C[1] << 8));
    D_8007782C += 2;
    data->unk190.unk0 = (s32)(data->unk190.unk0 | 0x20000000);
    data->unk220 = (s32)(product >> 8);
    return 1;
}
