// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

void func_8004AE80(ScriptCtx* ctx, s32 index) {
    if (index < 0 || index >= 0x11) {
        g_ErrorCount++;
        return;
    }
    D_8006FC94[index](ctx);
}
