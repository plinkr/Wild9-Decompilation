// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_80034F7C(ScriptCtx* ctx) {
    u8 op;
    EntityData* data;
    EntityData* other;
    s8 result;

    D_8007782C_READ8(op);
    data = ctx->unk44->data;
    result = 0;
    switch (op) {
    case 0x12:
        if (data->unk190.unk45 == -1) {
            result = 1;
        }
        break;

    case 0x13:
        if (data->unk190.unk45 == 1) {
            result = 1;
        }
        break;

    case 0x14:
        if (data->unk190.unk45 == data->unk3B4.unk18) {
            result = 1;
        }
        break;

    case 0x15:
        if (data->unk190.unk45 != data->unk3B4.unk18) {
            result = 1;
        }
        break;

    case 0x1E:
        if (data->unk3B4.unk0 != NULL) {
            other = data->unk3B4.unk0->data;
            if (other->unk0 == data->unk3B4.unk8) {
                if ((other->unk190.unk45 == -1 && data->unk3B4.unk18 == 1) ||
                    (other->unk190.unk45 == 1 && data->unk3B4.unk18 == -1)) {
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
