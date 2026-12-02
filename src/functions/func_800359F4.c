// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_800359F4(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    s32 product;

    product = data->unk190.unk24 * func_8003BF24_inline();
    data->unk190.unk0 |= 0x10000000;
    data->unk190.unk4C[1].unk4 = product >> 8;
    return 1;
}
