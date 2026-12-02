// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_80033A44(ScriptCtx* ctx) {
    s32 value = func_8003BF24_inline();
    EntityData* target = ctx->unk44->data;

    func_80033908(&target->unk190, value);
    target->unk190.unk4C[0].unk0 = target->unk190.unk4C[0].unk4;
    return 1;
}
