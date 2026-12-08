// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "world.h"

s32 func_80036E88(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 which = func_8003BE8C_inline();
    u8 field = func_8003BE8C_inline();
    u8 dst = func_8003BE8C_inline();

    ent = ScriptSelectEntity(ent, which);
    if (ent != NULL) {
        ctx->unk8[dst] = func_80036C18(ent->data, field);
    }
    return 1;
}
