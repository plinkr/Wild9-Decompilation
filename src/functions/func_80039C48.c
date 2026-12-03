// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_80039C48(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;

    func_800188E8(&data->unk2CC, D_8007789C[0], D_80077B10[0], D_80077918[0]);
    func_80019718(data, &D_8007F6B0, 1);
    data->unk4.half[0] = 0;
    func_8004B2FC();
    func_80055090();
    return 1;
}
