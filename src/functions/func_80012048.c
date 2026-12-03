// SPDX-License-Identifier: AGPL-3.0-or-later
// https://decomp.me/scratch/KvoM0

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_80012048(void) {
    D_8007B350_Type* base = &D_8007B350.vars;
    register s32 flags asm("v1");
    register s32 value asm("v0");

    flags = base->unk308;
    value = flags & 1;
    if (value != 0) {
        value = flags & ~1;
        base->unk308 = value;
        func_8001D400();

        value = base->unk308;
        if (value == 0) {
            func_8004EF08();
        }
    }
}
