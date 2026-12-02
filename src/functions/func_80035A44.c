// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80035A44(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    s32 product;
    s32 value;

    product = data->unk190.unk24 * func_8003BF24_inline();
    data->unk190.unk0 |= 0x10000000;
    value = product >> 8;
    data->unk190.unk4C[1].unk4 = value;
    data->unk190.unk4C[1].unk0 = value;
    return 1;
}
