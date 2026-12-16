// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "path.h"

void func_80032658(ScriptCtx* ctx) {
    D_8007768C_Node* node;
    EntityData* targetData;
    EntityData* data = ctx->unk44->data;
    s32 type = ctx->unk8[4];
    s32 subtype = ctx->unk8[5];
    s32 id = ctx->unk8[6];

    data->target.entity = NULL;
    if (D_8007768C != NULL) {
        for (node = D_8007768C->unk10; node != NULL; node = node->next) {
            if (node->unkC == type && node->unkE == subtype &&
                node->unk4 == id && node->unk8 != NULL) {
                targetData = node->unk8->data;
                data->target.entity = node->unk8;
                data->target.generation = targetData->generation;
                data->props.targetTimer = data->props.targetPeriod;
                PathStateMeasure(
                    &data->pathState, &targetData->pathState, &data->target);
                return;
            }
        }
    }
}
