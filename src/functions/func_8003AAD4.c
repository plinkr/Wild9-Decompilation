// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "world.h"

s32 func_8003AAD4(ScriptCtx* ctx) {
    s32 flags;
    Entity* ent;
    EntityData* data;
    s32 set;

    flags = func_8003BE8C_inline();
    ent = ScriptSelectEntity(ctx->unk44, flags & 0x7F);
    if (ent != NULL) {
        data = ent->data;
        set = 0;
        if (data->props.flags & 4) {
            set = 1;
        }
        if (flags & 0x80) {
            set = !set;
        }
        if (set) {
            return 1;
        }
        func_8003BF84_inline();
    }
    return 1;
}
