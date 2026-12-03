// SPDX-License-Identifier: AGPL-3.0-or-later

#include "decomp.h"

void func_8002C9F8(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;

    if (!(data->unk190.unk0 & 0x1000000)) {
        data->unk190.unkBE[2].unk4 = 0;
    }
    data->unk190.unkBE[2].unk0 |= 4;
    if (data->unk190.unkBE[2].unk2 < -0x200) {
        data->unk190.unkBE[2].unk2 = -0x200;
        data->unk190.unkBE[2].unk6 = -data->unk190.unkBE[2].unk6 >> 1;
    } else if (data->unk190.unkBE[2].unk2 > 0x200) {
        data->unk190.unkBE[2].unk2 = 0x200;
        data->unk190.unkBE[2].unk6 = -data->unk190.unkBE[2].unk6 >> 1;
    }
    data->unk190.unkBE[2].unk8 = 1;
    data->unk190.unkBE[2].unkA = 0x20;
    data->unk190.unkBE[2].unkC = 0xCCC;
    data->unk190.unkBE[2].unk0 &= ~1;
}
