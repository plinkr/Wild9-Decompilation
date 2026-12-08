// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_8003B5A4(ScriptCtx* ctx) {
    s32 pos[3];
    EntityData* data;
    D_8007768C_Node* node;
    s32 dst;
    s32 value;

    data = ctx->unk44->data;
    dst = func_8003BE8C_inline();
    value = 0;
    node = data->unk3E0;
    if (node != NULL) {
        pos[0] = node->unk20 << 12;
        pos[2] = node->unk28 << 12;
        value = func_8002AA9C(&data->pathState, pos);
    }
    ctx->unk8[dst] = value >> 12;
    return 1;
}
