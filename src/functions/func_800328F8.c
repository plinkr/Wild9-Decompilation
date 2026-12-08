// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "path.h"

s32 func_800328F8(ScriptCtx* ctx) {
    Entity* ent;
    EntityData* data;
    s32 subtype;
    s32 list;
    s32 type;
    Entity* other;

    subtype = func_8003BF08_inline();
    list = func_8003BF24_inline();
    type = func_8003BF24_inline();
    ent = ctx->unk44;
    data = ent->data;
    if (list >= 0x10 || type > 0xF0) {
        return 0;
    }
    other = func_8002A6EC(list, type, subtype, ent);
    data->target.entity = other;
    if (other != NULL) {
        EntityData* otherData = other->data;

        data->target.generation = otherData->unk0;
        data->props.targetTimer = data->props.targetPeriod;
        PathStateMeasure(
            &data->pathState, &otherData->pathState, &data->target);
    }
    return 1;
}
