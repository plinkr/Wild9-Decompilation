// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_800369E4(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    EntityData* other;
    u8 op;
    u8 value;
    u8 result;

    if (data->unk3B4.unk0 != NULL) {
        other = data->unk3B4.unk0->data;
        if (other->unk0 != data->unk3B4.unk8) {
            other = NULL;
        }
    } else {
        other = NULL;
    }
    D_8007782C_READ8(op);
    value = func_8003BE8C_inline();
    result = 0;
    switch (op) {
    case 0:
        data->unk190.unk44 = value;
        result = 1;
        break;

    case 1:
        if (data->unk190.unk44 == value) {
            result = 1;
        }
        break;

    case 2:
        if (data->unk190.unk44 != value) {
            result = 1;
        }
        break;

    case 3:
        if (other != NULL && other->unk190.unk44 == value) {
            result = 1;
        }
        break;

    case 4:
        if (other != NULL && other->unk190.unk44 != value) {
            result = 1;
        }
        break;
    }
    if (!result) {
        func_8003BF84_inline();
    }
    return 1;
}
