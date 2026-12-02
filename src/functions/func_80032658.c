// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_80032658(ScriptCtx* ctx) {
    D_8007768C_Node* node;
    EntityData* targetData;
    EntityData* data = ctx->unk44->data;
    s32 type = ctx->unk8[4];
    s32 subtype = ctx->unk8[5];
    s32 id = ctx->unk8[6];

    data->unk3B4.unk0 = NULL;
    if (D_8007768C != NULL) {
        for (node = D_8007768C->unk10; node != NULL; node = node->next) {
            if (node->unkC == type && node->unkE == subtype &&
                node->unk4 == id && node->unk8 != NULL) {
                targetData = node->unk8->data;
                data->unk3B4.unk0 = node->unk8;
                data->unk3B4.unk8 = targetData->unk0;
                data->unk190.unk2A = data->unk190.unk28;
                func_80018B7C(
                    &data->unk2CC, &targetData->unk2CC, &data->unk3B4);
                return;
            }
        }
    }
}
