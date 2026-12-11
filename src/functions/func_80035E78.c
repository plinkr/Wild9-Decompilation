// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "rng.h"

// Random branch: takes the first of `count` entries whose chance is at least a
// roll in 0..0x7F and jumps the stream to its offset (with bit 0x80 of the
// count, calls it like func_800341B4). With no entries, one chance byte decides
// whether the next command is skipped.
s32 func_80035E78(ScriptCtx* ctx) {
    u32 chance[16];
    u16 offset[16];
    u32 roll = RngNext() & 0x7F;
    u8 count = func_8003BE8C_inline();
    u8 call;
    s32 i;

    if (count == 0) {
        chance[0] = func_8003BE8C_inline();
        if (chance[0] < roll) {
            func_8003BF84_inline();
        }
        return 1;
    }
    call = count & 0x80;
    count &= 0x7F;
    for (i = 0; i < count; i++) {
        chance[i] = func_8003BE8C_inline();
        offset[i] = func_8003BEA8_inline();
    }
    for (i = 0; i < count; i++) {
        if (chance[i] >= roll) {
            if (!call) {
                g_ScriptPc = ctx->unk4C + offset[i];
                break;
            }
            if (ctx->unk60 != NULL) {
                g_ScriptPc = NULL;
                return 0;
            }
            ctx->unk60 = g_ScriptPc;
            g_ScriptPc = ctx->unk4C + offset[i];
            break;
        }
    }
    return 1;
}
