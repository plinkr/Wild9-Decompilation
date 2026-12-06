// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

u32 func_8003BECC(void) {
    u8* cursor = g_ScriptPc;
    u32 value =
        cursor[0] | (cursor[1] << 8) | (cursor[2] << 16) | (cursor[3] << 24);

    g_ScriptPc = cursor + 4;
    return value;
}
