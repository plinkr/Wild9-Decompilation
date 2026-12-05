// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_8002AB50(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    EntityData* holder;
    s32 value;

    data->unk160[2] = 1;
    data->unk160[3] = 1;
    D_80077864 = NULL;
    data->unk160[0] = 0;
    data->unk190.unkBE[0].unk0 |= 0x4000;
    holder = data->unk3D0->data;
    holder->unk160[8] = 0;
    data->unk3B4.unk0 = holder->unk3B4.unk0;
    func_80018A28(&holder->unk2CC, &data->unk2CC);
    data->unk3E4 = func_8004C464(&data->unk2CC.unk20);
    if (data->unk3E4 == NULL) {
        data->unk4.half[0] |= 0x10;
        return;
    }
    if (holder->unk190.unk45 == -1) {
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
