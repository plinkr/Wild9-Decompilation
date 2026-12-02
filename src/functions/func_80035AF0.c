// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80035AF0(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    s32 value;

    // !FAKE: the operand and the result share `value`; separate locals put
    // the result in $v0 and the return value after the store.
    value = ctx->unk8[func_8003BE8C_inline()];
    value = data->unk190.unk24 * value >> 8;
    data->unk190.unk0 |= 0x10000000;
    data->unk190.unk4C[1].unk4 = value;
    data->unk190.unk4C[1].unk0 = value;
    return 1;
}
