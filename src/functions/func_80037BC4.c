// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_80037BC4(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 value = func_8003BE8C_inline();
    EntityData* data = ent->data;

    func_80029178(ent);
    data->unk8 = value;
    func_8002905C(ent);
    return 1;
}
