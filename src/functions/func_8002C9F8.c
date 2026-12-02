// SPDX-License-Identifier: AGPL-3.0-or-later

#include "decomp.h"

void func_8002C9F8(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;

    if (!(data->unk190.unk0 & 0x1000000)) {
        data->unk26E = 0;
    }
    data->unk26A |= 4;
    if (data->unk26C < -0x200) {
        data->unk26C = -0x200;
        data->unk270 = -data->unk270 >> 1;
    } else if (data->unk26C > 0x200) {
        data->unk26C = 0x200;
        data->unk270 = -data->unk270 >> 1;
    }
    data->unk272 = 1;
    data->unk274 = 0x20;
    data->unk276 = 0xCCC;
    data->unk26A &= ~1;
}
