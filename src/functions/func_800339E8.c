// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_800339E8(ScriptCtx* ctx) {
    u8 index;
    EntityData* target;

    D_8007782C_READ8(index);
    target = ctx->unk44->data;
    func_80033908(&target->unk190, ctx->unk8[index]);
    target->unk190.unk4C[0].unk0 = target->unk190.unk4C[0].unk4;
    return 1;
}
