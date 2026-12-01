// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

void func_8001D96C(s32 arg0, s32 arg1) {
    s32* p;

    if (((D_8007B350.unk0[11] != 0) && (D_8007754C != 6)) ||
        ((arg1 & 0xFF) == 0)) {
        // Taking the element's address computes the index before the table
        // base, as the ROM does; a plain D_80077708[arg0] store loads the base
        // first.
        p = &D_80077708[arg0];
        *p = arg1 & 0xFF;
    }
}
