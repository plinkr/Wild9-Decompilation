// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_80031CC4(ScriptCtx* ctx) {
    s32 temp_a0;

    temp_a0 = ctx->unk8[4];
    if (temp_a0 < 0) {
        func_8001D490();
        return;
    }
    func_8001D4DC(temp_a0);
}
