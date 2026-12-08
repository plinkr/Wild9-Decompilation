// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "world.h"

s32 func_80037228(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 which = func_8003BE8C_inline();
    u8 op = func_8003BE8C_inline();
    u8 field = func_8003BE8C_inline();
    s32 value = ctx->unk8[func_8003BE8C_inline()];

    ent = ScriptSelectEntity(ent, which);
    if (ent != NULL) {
        func_80036D64(ent->data, field, op, value);
    }
    return 1;
}
