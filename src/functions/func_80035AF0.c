// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80035AF0(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    s32 value;

    // Operand and result share value: dying twice, it gets the ROM's $v1.
    value = ctx->unk8[func_8003BE8C_inline()];
    value = data->props.unk24 * value >> 8;
    data->props.flags |= 0x10000000;
    data->props.velocity[1].targetSpeed = value;
    data->props.velocity[1].speed = value;
    return 1;
}
