// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

s32 func_80032A68(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    Entity* other = func_8002A418(ctx->unk44);

    data->unk3B4.unk0 = other;
    if (other != NULL) {
        EntityData* otherData = other->data;

        data->unk3B4.unk8 = otherData->unk0;
        data->unk190.unk2A = data->unk190.unk28;
        func_80018B7C(&data->unk2CC, &otherData->unk2CC, &data->unk3B4);
    }
    return 1;
}
