// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_80034920(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    s32 value = ((data->unk3F8 - D_80081258.unk4) >> 2) + 0x40;

    if (value < 0x20) {
        value = 0x20;
    }
    if (value >= 0x60) {
        value = 0x5F;
    }
    return value;
}
