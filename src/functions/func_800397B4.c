// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_800397B4(ScriptCtx* ctx) {
    u8 which;
    u8 axis;
    s32 value;
    EntityData* data;
    s16 scale;

    which = func_8003BE8C_inline();
    D_8007782C_READ8(axis);
    data = ctx->unk44->data;
    scale = ctx->unk8[12];
    switch (axis) {
    case 0:
        value = D_8007C788[0].unk8;
        break;
    case 1:
        value = D_8007C788[0].unkA;
        break;
    case 2:
        value = D_8007C788[0].unkC;
        break;
    case 3:
        value = D_8007C788[0].unkE;
        break;
    default:
        D_80077558++;
        return 1;
    }
    if (value > 0) {
        value = 0x80;
    }
    if (value < 0) {
        value = -0x80;
    }
    value = func_80024300(data->unk190.unk8 * scale, value, 15);
    switch (which) {
    case 1:
        data->unk190.unk4C[0].unk4 = value;
        data->unk190.unk0 |= 0x08000000;
        break;
    case 2:
        data->unk190.unk4C[1].unk4 = value;
        data->unk190.unk0 |= 0x10000000;
        break;
    case 4:
        data->unk190.unk4C[2].unk4 = value;
        data->unk190.unk0 |= 0x20000000;
        break;
    }
    return 1;
}
