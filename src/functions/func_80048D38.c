// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

// The script block holds offsets from its start: D_80077884 keeps that start
// as an address, D_80077970 the offset table at slot 4's offset.
void func_80048D38(ScriptCtx* ctx) {
    s32 base;
    s32* table;

    if (D_80077884 == 0) {
        base = (s32)ctx->unk4C;
        table = (s32*)(ctx->unk8[4] + base);
        D_80077884 = base;
        D_80077970 = table;
        D_80077BA0 = (s32*)(table[D_80077A3C++] + base);
    }
}
