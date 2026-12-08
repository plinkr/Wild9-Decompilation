// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_80033A44(ScriptCtx* ctx) {
    s32 value = func_8003BF24_inline();
    EntityData* target = ctx->unk44->data;

    func_80033908(&target->props, value);
    target->props.velocity[0].speed = target->props.velocity[0].targetSpeed;
    return 1;
}
