// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "decomp.h"
#include "globals.h"

void func_8001DA00(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        D_8007C100[i].unk0 = 0;
        D_8007C100[i].unk4 = 0;
        D_8007C100[i].unk8 = 0;
        D_8007C100[i].unkC = 0;
    }
}
