// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "path.h"

void func_8002AB50(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    EntityData* holder;
    s32 value;

    data->unk160[2] = 1;
    data->unk160[3] = 1;
    D_80077864 = NULL;
    data->unk160[0] = 0;
    data->props.rot[0].flags |= 0x4000;
    holder = data->parent->data;
    holder->unk160[8] = 0;
    data->target.entity = holder->target.entity;
    PathStateCopy(&holder->pathState, &data->pathState);
    data->unk3E4 = func_8004C464(&data->pathState.x);
    if (data->unk3E4 == NULL) {
        data->unk4.half[0] |= 0x10;
        return;
    }
    if (holder->props.unk45 == -1) {
        value = D_8006E4E4[D_8007C788[0].unk0 & 0xF];
    } else {
        value = D_8006E504[D_8007C788[0].unk0 & 0xF];
    }
    data->unk160[4] = value;
    ctx->unk8[8] = value;
    ctx->unk8[11] = 0x80;
    ctx->unk8[5] = 0;
    ctx->unk8[6] = 0;
    ctx->unk8[7] = 0;
    ctx->unk8[9] = 0;
    ctx->unk8[10] = 0;
    ctx->unk8[12] = 8;
}
