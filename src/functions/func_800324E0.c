// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

void func_800324E0(ScriptCtx* ctx) {
    s32 slot4 = ctx->unk8[4];
    s32 slot5 = ctx->unk8[5];
    s32 slot6 = ctx->unk8[6];
    s32 slot7 = ctx->unk8[7];

    func_80032120(slot4, slot5, slot6, slot7, 1);
}
