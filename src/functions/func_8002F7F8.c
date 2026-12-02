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
        data->unk24E |= 3;
        scaled = (value * 25734) >> 13;
        if (scaled != 0) {
            data->unk254 = 32 / scaled;
        } else {
            data->unk254 = 32;
        }
        data->unk252 = data->unk254;
        if (!(data->unk190.unk4 & 0xC0000)) {
            data->unk254 += func_8001F7B4() & 0x3F;
        }
        data->unk190.unk0 |= 0x400;
    }
}
