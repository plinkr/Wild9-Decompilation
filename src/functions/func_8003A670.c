// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_8003A670(ScriptCtx* ctx) {
    s32 op = func_8003BE8C_inline();
    s32 index = op & 0xF;
    EntityData* data = ctx->unk44->data;

    if (op & 0x80) {
        if (data->unk3E0 != NULL) {
            data->unk3E0->unk4 = ctx->unk8[index];
        }
    } else if (data->unk3E0 != NULL) {
        ctx->unk8[index] = data->unk3E0->unk4;
    } else {
        ctx->unk8[index] = 0;
    }
    return 1;
}
