// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80039718(ScriptCtx* ctx) {
    u8 axis;
    s8 index;
    s32 value;
    Entity* ent;
    EntityData* data;

    D_8007782C_READ8(axis);
    index = func_8003BF08_inline();
    value = ctx->unk8[index];
    ent = ctx->unk44;
    data = ent->data;
    switch (axis) {
    case 1:
        ent->unk18.t[0] = value;
        data->unk2CC.unk20 = value;
        break;
    case 2:
        ent->unk18.t[1] = value;
        data->unk2CC.unk24 = value;
        break;
    case 4:
        ent->unk18.t[2] = value;
        data->unk2CC.unk28 = value;
        break;
    }
    return 1;
}
