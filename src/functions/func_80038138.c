// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80038138(ScriptCtx* ctx) {
    s32 i;
    s32 found = 0;
    EntityData* data = ctx->unk44->data;
    func_80043764_Spot* spot = data->unk334;
    u8 mode = func_8003BE8C_inline();
    u16 id = func_8003BEA8_inline();

    for (i = 0; i < data->unk30C[5]; i++, spot++) {
        if (spot->unk0 == id) {
            found = 1;
            break;
        }
    }
    if (mode == 2 && found == 1) {
        found = 1;
    } else if (mode == 3 && found == 0) {
        found = 1;
    } else {
        found = 0;
    }
    if (!found) {
        func_8003BF84_inline();
    }
    return 1;
}
