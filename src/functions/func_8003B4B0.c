// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "globals.h"
#include "path.h"

s32 func_8003B4B0(ScriptCtx* ctx) {
    Entity* ent;
    EntityData* data;
    D_8007768C_Node* node;
    s32 frame;
    s32 offset;

    ent = ctx->unk44;
    frame = func_8003BF08_inline();
    offset = func_8003BF08_inline();
    g_ScriptPc++;
    data = ent->data;
    node = data->unk3E0;
    if (node == NULL) {
        return 1;
    }
    data->pathState.path = data->pathState.paths + node->unk12;
    data->pathState.point = node->unk14;
    data->pathState.step = node->unk16;
    PathPointEval(&data->pathState);
    PathMove(&data->pathState, ctx->unk8[frame], 0);
    ent->matrix.t[1] = data->pathState.y =
        (node->unk24 << 12) + ctx->unk8[offset];
    return 1;
}
