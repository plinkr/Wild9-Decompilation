// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

// Runs command `index` of the table D_8006FC94.
void func_8004AE80(ScriptCtx* ctx, s32 index) {
    if (index < 0 || index >= 0x11) {
        D_80077558++;
        return;
    }
    D_8006FC94[index](ctx);
}
