// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_80037E70(ScriptCtx* ctx) {
    u8 indirect = func_8003BE8C_inline();
    u32 index = func_8003BEA8_inline();
    u8 op = func_8003BE8C_inline();
    s32 value = func_8003BF48_inline();

    if (indirect) {
        if (index > 0x10) {
            return 1;
        }
        index = ctx->unk8[index];
    }
    if (index < 0x15F) {
        if (!func_80037DD4(D_8007B350.words[index], op, value)) {
            func_8003BF84_inline();
        }
    }
    return 1;
}
