// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"

// Skips the instruction at the g_ScriptPc stream.
void func_8003BF84(void) {
    if (*g_ScriptPc >= 0xBC) {
        g_ErrorCount++;
        return;
    }
    g_ScriptPc += D_8006E8C8[*g_ScriptPc].size;
}
