// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

// Runs command `index` of the table D_8006E7EC.
void func_80032728(ScriptCtx* ctx, s32 index) {
    if (index < 0 || index >= 0x37) {
        D_80077558++;
        return;
    }
    D_8006E7EC[index](ctx);
}
