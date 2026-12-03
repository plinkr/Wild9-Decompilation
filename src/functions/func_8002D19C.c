// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_8002D19C(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    s32 angle;
    s32 speed;
    s32 divisor;
    s32 value;

    if (!(data->unk190.unk0 & 0xC0000)) {
        return;
    }
    if (data->unk190.unk0 & 0x40000) {
        if (data->unk2CC.unk36 > 0x800) {
            angle = data->unk2CC.unk36 - 0x1000;
        } else {
            angle = data->unk2CC.unk36;
        }
    } else {
        angle = 0;
    }
    speed = (angle * data->unk190.unk8) >> 9;
    if (D_80077B38->unk8 != 0) {
        speed += func_80024300(D_80077B38->unk8, data->unk190.unk8, 7);
        data->unk190.unk0 |= 0x8000000;
        if (data->unk190.unk45 == 1) {
            data->unk190.unk4C[0].unk4 = speed;
        } else {
            data->unk190.unk4C[0].unk4 = -speed;
        }
    } else if (speed < -0x13FFF || speed > 0x13FFF) {
        data->unk190.unk0 |= 0x8000000;
        if (data->unk190.unk45 == 1) {
            data->unk190.unk4C[0].unk4 = speed;
        } else {
            data->unk190.unk4C[0].unk4 = -speed;
        }
    } else {
        data->unk190.unk0 &= ~0x8000000;
    }
    divisor = (data->unk190.unk36 * 12867) >> 12;
    value = data->unk190.unk4C[0].unk0 / divisor;
    data->unk190.unkBE[0].unk0 |= 1;
    data->unk190.unkBE[0].unk6 = value;
    data->unk190.unkBE[0].unk4 = value;
    if (!(data->unk190.unk4 & 0xC0000)) {
        data->unk190.unkBE[0].unk6 += func_8001F7B4() & 0x3F;
    }
}
