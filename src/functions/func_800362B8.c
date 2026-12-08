// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "script.h"
#include "world.h"

s32 func_800362B8(ScriptCtx* ctx) {
    u8 which;
    u8 index;
    EntityData* data;

    SCRIPT_READ8(which);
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
        ctx->unk44 = data->target.entity;
        break;
    case 3:
        ctx->unk44 = D_80077760;
        break;
    case 4:
        ctx->unk44 = data->held;
        break;
    case 5:
        ctx->unk44 = data->parent;
        break;
    case 6:
        ctx->unk44 = data->contact;
        break;
    case 7:
        ctx->unk44 = g_PlayerEntity;
        break;
    case 8:
        ctx->unk44 = (Entity*)ctx->unk8[index];
        break;
    }
    return 1;
}
