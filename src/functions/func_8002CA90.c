// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_8002CA90(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    u8 unkC = data->unk2CC.unkC;
    s16 unkE = data->unk2CC.unkE;
    s16 unk10 = data->unk2CC.unk10;

    D_8007789C[0] = unkC;
    D_80077B10[0] = unkE;
    D_80077918[0] = unk10;
    func_80055058();
    func_8004B494();
}
