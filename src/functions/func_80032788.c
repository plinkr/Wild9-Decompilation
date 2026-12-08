// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "path.h"

s32 func_80032788(ScriptCtx* ctx) {
    s32 kind;
    s32 type;
    s32 subtype;
    EntityData* data;
    Entity* other;

    kind = func_8003BF08_inline();
    type = func_8003BF24_inline();
    subtype = func_8003BF24_inline();
    data = ctx->unk44->data;
    if (type >= 0x10 || subtype > 0xF0) {
        return 0;
    }
    other = func_8002A13C(ctx->unk44, type, subtype, kind);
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
