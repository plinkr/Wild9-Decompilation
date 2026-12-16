// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_80034F7C(ScriptCtx* ctx) {
    u8 op;
    EntityData* data;
    EntityData* other;
    s8 result;

    SCRIPT_READ8(op);
    data = ctx->unk44->data;
    result = 0;
    switch (op) {
    case 0x12:
        if (data->props.unk45 == -1) {
            result = 1;
        }
        break;

    case 0x13:
        if (data->props.unk45 == 1) {
            result = 1;
        }
        break;

    case 0x14:
        if (data->props.unk45 == data->target.side) {
            result = 1;
        }
        break;

    case 0x15:
        if (data->props.unk45 != data->target.side) {
            result = 1;
        }
        break;

    case 0x1E:
        if (data->target.entity != NULL) {
            other = data->target.entity->data;
            if (other->generation == data->target.generation) {
                if ((other->props.unk45 == -1 && data->target.side == 1) ||
                    (other->props.unk45 == 1 && data->target.side == -1)) {
                    result = 1;
                }
            }
        }
        break;
    }
    if (!result) {
        func_8003BF84_inline();
    }
    return 1;
}
