// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8002F7F8(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    s32 value;
    s32 scaled;

    if (ctx->unk8[4] == -1) {
        value = data->unk190.unk36;
    } else {
        value = ctx->unk8[5];
    }
    if (data->unk190.unk0 & 0xC0000) {
        data->unk190.unkBE[0].unk0 |= 3;
        scaled = (value * 25734) >> 13;
        if (scaled != 0) {
            data->unk190.unkBE[0].unk6 = 32 / scaled;
        } else {
            data->unk190.unkBE[0].unk6 = 32;
        }
        data->unk190.unkBE[0].unk4 = data->unk190.unkBE[0].unk6;
        if (!(data->unk190.unk4 & 0xC0000)) {
            data->unk190.unkBE[0].unk6 += func_8001F7B4() & 0x3F;
        }
        data->unk190.unk0 |= 0x400;
    }
}
