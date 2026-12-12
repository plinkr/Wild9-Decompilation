// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "path.h"

s32 func_80033B44(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    u8 op = func_8003BE8C_inline();
    s32 value = func_8003BF24_inline();
    EntityData* data = ent->data;

    if (op & 0x80) {
        value = ctx->unk8[value];
    } else {
        value <<= 12;
    }
    switch (op & 0xF) {
    case 1:
        PathMove(&data->pathState, value, data->props.width);
        break;

    case 2:
        data->pathState.y += value;
        ent->matrix.t[1] += value;
        break;

    case 4:
        data->pathState.z += value;
        break;
    }
    return 1;
}
