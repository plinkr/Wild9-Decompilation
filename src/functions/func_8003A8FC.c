// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_8003A8FC(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;

    if (data->unk3E0 != NULL && !(data->unk3E0->unk10 & 4)) {
        func_8003BF84_inline();
    }
    return 1;
}
