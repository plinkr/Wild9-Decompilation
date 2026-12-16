// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "path.h"

s32 func_80032A68(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    Entity* other = func_8002A418(ctx->unk44);

    data->target.entity = other;
    if (other != NULL) {
        EntityData* otherData = other->data;

        data->target.generation = otherData->generation;
        data->props.targetTimer = data->props.targetPeriod;
        PathStateMeasure(
            &data->pathState, &otherData->pathState, &data->target);
    }
    return 1;
}
