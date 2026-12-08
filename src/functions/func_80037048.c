// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "world.h"

s32 func_80037048(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 which = func_8003BE8C_inline();
    u8 field = func_8003BE8C_inline();
    s32 value = func_8003BF48_inline();

    ent = ScriptSelectEntity(ent, which);
    if (ent != NULL) {
        func_80036CC4(ent->data, field, value);
    }
    return 1;
}
