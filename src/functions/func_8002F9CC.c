// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

void func_8002F9CC(ScriptCtx* ctx) {
    s32 slot4 = ctx->unk8[4];
    s32 slot5 = ctx->unk8[5];
    s32 slot6 = ctx->unk8[6];
    s32 slot0 = ctx->unk8[0];

    func_80025E3C(ctx->unk4C + ctx->unk8[7], slot4, slot5, slot6, slot0);
}
