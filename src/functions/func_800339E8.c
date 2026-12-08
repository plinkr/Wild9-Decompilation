// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_800339E8(ScriptCtx* ctx) {
    u8 index;
    EntityData* target;

    SCRIPT_READ8(index);
    target = ctx->unk44->data;
    func_80033908(&target->props, ctx->unk8[index]);
    target->props.velocity[0].speed = target->props.velocity[0].targetSpeed;
    return 1;
}
