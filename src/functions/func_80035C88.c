// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80035C88(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    EntityData* other;
    u8 expect;
    s32 value;
    s32 found;
    s32 i;

    if (data->unk3B4.unk0 != NULL) {
        other = data->unk3B4.unk0->data;
        if (other->unk0 != data->unk3B4.unk8) {
            func_8003BF84_inline();
            return 1;
        }
    } else {
        func_8003BF84_inline();
        return 1;
    }
    expect = func_8003BE8C_inline();
    value = func_8003BE8C_inline();
    found = 0;
    for (i = 0; i < 2; i++) {
        if (value == other->unk2CC.unk3A[i]) {
            found = 1;
            break;
        }
    }
    if (found != expect) {
        func_8003BF84_inline();
    }
    return 1;
}
