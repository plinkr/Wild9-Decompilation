// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "text.h"

void func_8002FA44(ScriptCtx* ctx) {
    s32 x = ctx->unk8[4];
    s32 y = ctx->unk8[5];
    s32 mode = ctx->unk8[6];
    s32 value = ctx->unk8[7];

    if (mode < 0) {
        sprintf(D_8007C7A8, D_800775B8, value);
    } else {
        sprintf(D_8007C7A8, D_800775C0, value);
    }
    TextPrint(D_8007C7A8, x, y, mode & 0xFF);
}
