// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_8003BEA8(void) {
    u8* cursor = g_ScriptPc;
    u16 value = cursor[0] | (cursor[1] << 8);

    g_ScriptPc = cursor + 2;
    return value;
}
