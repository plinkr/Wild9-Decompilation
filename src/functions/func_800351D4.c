// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "path.h"

s32 func_800351D4(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    func_8001938C_Out out;
    s8 found = 0;

    data->props.unk110.unk0 = 0xFFFF;
    if (func_8001938C(data, &out)) {
        if (out.unk6 == -1) {
            if (data->props.unk45 == -1) {
                found = 1;
            }
        } else if (data->props.unk45 == 1) {
            found = 1;
        }
        if (found) {
            data->props.unk110 = out;
        }
    }
    if (!found) {
        func_8003BF84_inline();
    }
    return 1;
}
