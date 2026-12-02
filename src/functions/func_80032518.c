// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_80032518(ScriptCtx* ctx) {
    func_80019718_State state;
    D_8007768C_Node* node;
    s32 type = ctx->unk8[4];
    s32 subtype = ctx->unk8[5];
    EntityData* data = ctx->unk44->data;
    s32 id;

    ctx->unk8[4] = -1;
    id = ctx->unk8[6];
    if (D_8007768C != NULL) {
        for (node = D_8007768C->unk10; node != NULL; node = node->next) {
            if (node->unkC == type && node->unkE == subtype &&
                node->unk4 == id) {
                func_80018A28(&data->unk2CC, &state);
                func_800188E8(&state, node->unk12, node->unk14, node->unk16);
                ctx->unk8[4] = state.unk30;
                return;
            }
        }
    }
}
