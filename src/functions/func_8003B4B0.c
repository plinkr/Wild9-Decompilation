// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "globals.h"

s32 func_8003B4B0(ScriptCtx* ctx) {
    Entity* ent;
    EntityData* data;
    D_8007768C_Node* node;
    s32 frame;
    s32 offset;

    ent = ctx->unk44;
    frame = func_8003BF08_inline();
    offset = func_8003BF08_inline();
    D_8007782C++;
    data = ent->data;
    node = data->unk3E0;
    if (node == NULL) {
        return 1;
    }
    data->unk2CC.unk4 = data->unk2CC.unk0 + node->unk12;
    data->unk2CC.unkE = node->unk14;
    data->unk2CC.unk10 = node->unk16;
    func_800185C4(&data->unk2CC);
    func_80017F00(&data->unk2CC, ctx->unk8[frame], 0);
    ent->unk18.t[1] = data->unk2CC.unk24 =
        (node->unk24 << 12) + ctx->unk8[offset];
    return 1;
}
