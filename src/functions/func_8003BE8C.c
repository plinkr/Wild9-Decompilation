// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_8003BE8C(void) {
    u8 value = *g_ScriptPc;

    g_ScriptPc++;
    return value;
}
