// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_8003A610(void) {
    u8 c;

    do {
        c = *g_ScriptPc;
        g_ScriptPc++;
    } while (c != 0);
    return 1;
}
