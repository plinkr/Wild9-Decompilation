// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "world.h"

s32 func_800370E4(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 which = func_8003BE8C_inline();
    u8 field = func_8003BE8C_inline();
    s32 value = ctx->unk8[func_8003BE8C_inline()];

    ent = ScriptSelectEntity(ent, which);
    if (ent != NULL) {
        func_80036CC4(ent->data, field, value);
    }
    return 1;
}
