// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

s32 func_80034860(ScriptCtx* ctx) {
    VECTOR delta;
    EntityData* data = ctx->unk44->data;
    s32 value;

    delta.vx = (data->unk2CC.unk20 - D_8007F6F0[0]) >> 12;
    delta.vy = (data->unk2CC.unk24 - D_8007F6F0[1]) >> 12;
    delta.vz = (data->unk2CC.unk28 - D_8007F6F0[2]) >> 12;
    value = func_80027CA8(&delta) - 4000;
    if (value < 0) {
        value = 0;
    }
    if (value > 0x4000) {
        value = 0x4000;
    }
    value = 0x3FFF - (value * 0x3FFF >> 14);
    if (value > 0x3FFF) {
        value = 0x3FFF;
    }
    if (value < 0) {
        value = 0;
    }
    return value;
}
