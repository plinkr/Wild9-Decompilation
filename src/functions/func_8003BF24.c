// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_8003BF24(void) {
    s32 lo = g_ScriptPc[0];
    s32 hi = (s8)g_ScriptPc[1];

    g_ScriptPc += 2;
    return lo | (hi << 8);
}
