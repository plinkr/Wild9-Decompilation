// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80037CD0(ScriptCtx* ctx) {
    u8 op = func_8003BE8C_inline();
    u32 index = func_8003BEA8_inline();
    s32 value = func_8003BF48_inline();
    s32* var;

    if (op >= 3) {
        if (index > 0x10) {
            return 1;
        }
        index = ctx->unk8[index];
    }
    if (index >= 0x15F) {
        return 1;
    }
    var = &D_8007B350.words[index];
    switch (op) {
    case 0:
    case 3:
        ctx->unk8[value] = *var;
        break;
    case 1:
    case 4:
        *var = value;
        break;
    case 2:
    case 5:
        *var = ctx->unk8[value];
        break;
    }
    return 1;
}
