// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80032DEC(ScriptCtx* ctx) {
    u8 index;
    EntityData* target;

    D_8007782C_READ8(index);
    target = ctx->unk44->data;
    target->unk2C = ctx->unk8[index];
    return 1;
}
