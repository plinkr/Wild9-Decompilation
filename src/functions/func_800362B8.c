// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "script.h"

s32 func_800362B8(ScriptCtx* ctx) {
    u8 which;
    u8 index;
    EntityData* data;

    D_8007782C_READ8(which);
    index = func_8003BE8C_inline();
    data = ctx->unk44->data;
    switch (which) {
    case 0:
        D_80077718 = ctx->unk44;
        break;
    case 1:
        ctx->unk44 = D_80077718;
        break;
    case 2:
        ctx->unk44 = data->unk3B4.unk0;
        break;
    case 3:
        ctx->unk44 = D_80077760;
        break;
    case 4:
        ctx->unk44 = data->unk3D4;
        break;
    case 5:
        ctx->unk44 = data->unk3D0;
        break;
    case 6:
        ctx->unk44 = data->unk3D8;
        break;
    case 7:
        ctx->unk44 = D_80077938;
        break;
    case 8:
        ctx->unk44 = (Entity*)ctx->unk8[index];
        break;
    }
    return 1;
}
