// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_80034BE8(ScriptCtx* ctx) {
    s8 op;
    s8 slot;
    EntityData* data;
    s8 value;
    s32 angle;
    s32 diff;

    angle = 0;
    op = func_8003BF08_inline();
    slot = func_8003BF08_inline();
    data = ctx->unk44->data;
    value = op;
    switch (op) {
    case 2:
        value = data->unk3B4.unk18;
        break;

    case 3:
        value = -data->unk3B4.unk18;
        break;

    case 4:
        value = -data->unk190.unk45;
        break;

    case 5:
        angle = ctx->unk8[slot];
        break;
    }
    data->unk190.unk45 = value;
    if (value != 5) {
        if (value == -1) {
            angle = -0x800;
        }
    }
    if (data->unk190.unkB0 == angle) {
        return 1;
    }
    data->unk190.unkB0 = angle;
    switch (data->unk190.unk0 & 3) {
    case 0:
        data->unk190.unkB4 = 0;
        data->unk190.unk46 = data->unk190.unkB0;
        break;

    case 1:
        diff = (data->unk190.unk46 - data->unk190.unkB0) & 0xFFF;
        if (diff == 0) {
            data->unk190.unkB4 = 0;
        } else if (diff > 0x800) {
            data->unk190.unkB4 = data->unk190.unkB2;
        } else {
            data->unk190.unkB4 = -data->unk190.unkB2;
        }
        break;

    case 2:
        diff = data->unk190.unkB0 - data->unk190.unk46;
        if (diff > 0x800) {
            diff -= 0x1000;
        } else if (diff < -0x800) {
            diff += 0x1000;
        }
        data->unk190.unkB4 = (diff * data->unk190.unkB2) >> 12;
        break;
    }
    return 1;
}
