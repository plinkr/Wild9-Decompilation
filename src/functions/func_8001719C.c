// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8001719C(EntityData* data, s32 delta, s32 limit) {
    s32 value;
    s32 over;

    if (data->unk190.unk0 & 0x40000) {
        value = data->unk190.unk4C[0].unk0 + delta;
        data->unk190.unk4C[0].unk0 = value;
        if (delta < 0) {
            limit = -limit;
            over = value < limit;
        } else {
            over = limit < value;
        }
        if (over) {
            data->unk190.unk4C[0].unk0 = limit;
        }
    }
}
