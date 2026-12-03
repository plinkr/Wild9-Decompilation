// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80037F9C(ScriptCtx* ctx) {
    u32 index = func_8003BEA8_inline();
    u8 mode = func_8003BE8C_inline();
    s32 mask = func_8003BF48_inline();
    s32 result;

    if (index & 0x8000) {
        index &= 0x7FFF;
        if (index > 0x10) {
            return 1;
        }
        index = ctx->unk8[index];
    }
    if (index >= 0x15F) {
        return 1;
    }
    index = D_8007B350.words[index];
    result = 0;
    index &= mask;
    switch (mode) {
    case 1:
        if (index != 0) {
            result = 1;
        }
        break;
    case 0:
        if (index == 0) {
            result = 1;
        }
        break;
    case 2:
        if (index == mask) {
            result = 1;
        }
        break;
    case 3:
        if (index != mask) {
            result = 1;
        }
        break;
    }
    if (!result) {
        func_8003BF84_inline();
    }
    return 1;
}
