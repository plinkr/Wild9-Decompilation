// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8002F5C4(ScriptCtx* ctx) {
    func_8002EF38_Point points[12];
    Entity* ent = ctx->unk44;
    EntityData* data = ent->data;

    data->unk400 = func_8002F590;
    func_8002EF38(ctx, ent, data, points);
    func_8002F234(ent, data, points);
    func_8002F384(points);
}
