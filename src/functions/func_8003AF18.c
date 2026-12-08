// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_8003AF18(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    s32 flags = data->props.unk11C;
    s16 result = 0;

    if (flags & 2) {
        if (data->props.unk128 == -1) {
            if (data->props.unk45 == -1) {
                result = (flags & 0x80) != 0;
            }
        } else if (data->props.unk45 == 1 && (flags & 0x40)) {
            result = 1;
        }
    }
    if (!result) {
        func_8003BF84_inline();
    } else {
        data->props.unk11C |= 1;
    }
    return 1;
}
