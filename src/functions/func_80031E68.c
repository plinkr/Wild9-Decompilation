// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "path.h"

void func_80031E68(ScriptCtx* ctx) {
    D_8007768C_Node* node;
    EntityData* data;
    s32 id;

    if (D_8007768C == NULL) {
        return;
    }
    node = D_8007768C->unk10;
    id = D_8007B350.vars.unk4F4;
    for (; node != NULL; node = node->next) {
        if (node->unkC == 0x19 && (node->unkE == 3 || node->unkE == 4) &&
            node->unk4 == id) {
            data = ctx->unk44->data;
            PathPlace(&data->pathState, node->unk12, node->unk14, node->unk16);
            CameraPathUpdate(data, &D_8007F6B0, 1);
            D_8007B350.vars.unk4F4 = node->unkE - 3;
            return;
        }
    }
    D_8007B350.vars.unk4F4 = 0;
}
