// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80035924(ScriptCtx* ctx) {
    s32 kind = func_8003BE8C_inline();
    EntityData* data = ctx->unk44->data;

    switch (kind) {
    case 8:
        if (data->animFlags & 0x80) {
            data->animFlags &= 0x7F;
            return 1;
        }
        break;
    case 0x1D:
        if (data->props.unkB4 == 0) {
            return 1;
        }
        break;
    default:
        ctx->unk58 = 1;
        return 1;
    }
    // Not yet: wait a frame and run this instruction again.
    ctx->unk58 = 1;
    g_ScriptPc -= 2;
    return 0;
}
