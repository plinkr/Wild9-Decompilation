// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_80037630(ScriptCtx* ctx) {
    s32 result = 0;
    u8 index = func_8003BE8C_inline();
    u8 mode = func_8003BE8C_inline();
    s32 mask = func_8003BF48_inline();
    s32 value = ctx->unk8[index];

    mask &= value;
    switch (mode) {
    case 1:
        if (mask != 0) {
            result = 1;
        }
        break;
    case 0:
        if (mask == 0) {
            result = 1;
        }
        break;
    case 2:
        if (mask == value) {
            result = 1;
        }
        break;
    case 3:
        if (mask != value) {
            result = 1;
        }
        break;
    }
    if (!result) {
        func_8003BF84_inline();
    }
    return 1;
}
