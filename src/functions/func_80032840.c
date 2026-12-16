// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "path.h"
#include "actor.h"

s32 func_80032840(ScriptCtx* ctx) {
    s32 variant;
    s32 list;
    s32 classId;
    EntityData* data;
    Entity* other;

    variant = func_8003BF08_inline();
    list = func_8003BF24_inline();
    classId = func_8003BF24_inline();
    data = ctx->unk44->data;
    //! @bug Both tests need `>=`, as in func_80032788, and `list` has no lower
    //! bound: func_8002AA08 indexes g_EntityLists with a negative one.
    if (list > ENTITY_LIST_COUNT || classId > ACTOR_CLASS_COUNT) {
        return 0;
    }
    other = func_8002AA08(list, classId, variant);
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
