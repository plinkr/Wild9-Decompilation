// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_8003549C(ScriptCtx* ctx) {
    s16 result = 0;
    s32 port = func_8003BE8C_inline();
    s32 mask = func_8003BF48_inline();
    EntityData* data;

    if ((mask & 0xC) == 0xC) {
        data = ctx->unk44->data;
        if (data->unk190.unk45 == -1) {
            mask &= ~4;
        } else {
            mask &= ~8;
        }
    }
    if (port & 4) {
        if (!(port & 2)) {
            if (D_8007C788[port & 1].unk4 & mask) {
                result = 1;
            }
        } else {
            if (!(D_8007C788[port & 1].unk4 & mask)) {
                result = 1;
            }
        }
    } else {
        if (!(port & 2)) {
            if (D_8007C788[port & 1].unk0 & mask) {
                result = 1;
            }
        } else {
            if (!(D_8007C788[port & 1].unk0 & mask)) {
                result = 1;
            }
        }
    }
    if (!result) {
        func_8003BF84_inline();
    }
    return 1;
}
