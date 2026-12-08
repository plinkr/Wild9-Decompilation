// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80039718(ScriptCtx* ctx) {
    u8 axis;
    s8 index;
    s32 value;
    Entity* ent;
    EntityData* data;

    SCRIPT_READ8(axis);
    index = func_8003BF08_inline();
    value = ctx->unk8[index];
    ent = ctx->unk44;
    data = ent->data;
    switch (axis) {
    case 1:
        ent->matrix.t[0] = value;
        data->pathState.x = value;
        break;
    case 2:
        ent->matrix.t[1] = value;
        data->pathState.y = value;
        break;
    case 4:
        ent->matrix.t[2] = value;
        data->pathState.z = value;
        break;
    }
    return 1;
}
