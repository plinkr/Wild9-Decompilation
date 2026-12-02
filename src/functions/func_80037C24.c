// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80037C24(ScriptCtx* ctx) {
    s32 mode = func_8003BE8C_inline();
    s32 value = func_8003BF08_inline();
    EntityData* data;

    if (mode & 0x80) {
        value = ctx->unk8[value];
    }
    data = ctx->unk44->data;
    switch (mode & 0x7F) {
    case 0:
        data->unk24 = value << 8;
        break;
    case 1:
        data->unk24 = 0x7FFFFF00;
        break;
    case 2:
        data->unk24 += value << 8;
        break;
    }
    return 1;
}
