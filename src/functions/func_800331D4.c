// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "world.h"

s32 func_800331D4(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 which = func_8003BF08_inline();
    EntityData* data;
    EntityData* otherData;
    Entity* other;

    data = ent->data;
    other = ScriptSelectEntity(ent, which);
    if (ent->unkC.half[1] != 5 || other == NULL ||
        other->unkC.half[1] != ent->unkC.half[1]) {
        return 1;
    }
    otherData = other->data;
    data->animFlags = otherData->animFlags;
    data->animTime = otherData->animCurTime;
    data->animSpeed = otherData->animSpeed;
    return 1;
}
