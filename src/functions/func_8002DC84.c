// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "world.h"

void func_8002DC84(ScriptCtx* ctx) {
    Entity* ent = ScriptSelectEntity(ctx->unk44, ctx->unk8[4]);
    EntityData* data;
    func_80043764_Spot* spot;
    s32 kind;
    s32 op;
    s32 i;

    if (ent == NULL) {
        return;
    }
    data = ent->data;
    kind = ctx->unk8[5];
    op = ctx->unk8[6];
    spot = data->unk334;
    for (i = 0; i < data->unk30C[5]; i++, spot++) {
        if (spot->unk0 == kind) {
            D_8006FCD8[op](ent, data, spot);
            return;
        }
    }
}
