// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80038138(ScriptCtx* ctx) {
    s32 i = 0;
    s32 found = 0;
    EntityData* data = ctx->unk44->data;
    u8 mode = func_8003BE8C_inline();
    s32 id = func_8003BEA8_inline();
    func_80043764_Spot* spot = data->unk334;
    // !FAKE: a second copy of `mode`; without it `mode` is not copied
    // into its own register.
    u8 test = mode;

    for (; i < data->unk30C[5]; i++, spot++) {
        // !FAKE: the narrowing gives the ROM's `andi 0xFFFF` in the loop
        // preheader; a u16 `id` drops it.
        if (spot->unk0 == (u16)id) {
            found = 1;
            break;
        }
    }
    if (test == 2 && found == 1) {
        found = 1;
    } else if (test == 3 && found == 0) {
        found = 1;
    } else {
        found = 0;
    }
    if (!found) {
        func_8003BF84_inline();
    }
    return 1;
}
