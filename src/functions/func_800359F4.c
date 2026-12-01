// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_800359F4(ScriptCtx* ctx) {
    s32 product;
    EntityData* data;

    data = ctx->unk44->data;
    product = data->unk190.unk24 * (D_8007782C[0] | ((s8)D_8007782C[1] << 8));
    D_8007782C += 2;
    data->unk190.unk0 = (s32)(data->unk190.unk0 | 0x10000000);
    data->unk200 = (s32)(product >> 8);
    return 1;
}
