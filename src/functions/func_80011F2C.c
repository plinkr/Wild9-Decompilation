// SPDX-License-Identifier: AGPL-3.0-or-later
// https://decomp.me/scratch/tuwSR

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_80011F2C(void) {
    D_8007B350_Type* base = &D_8007B350.vars;
    register s32 flags asm("v1");
    register s32 value asm("v0");

    flags = base->unk308;
    value = flags & 2;
    if (value == 0) {
        value = flags | 2;
        base->unk308 = value;
        func_8001D8DC(0, 0, 0);

        value = base->unk308 & 1;
        if (value == 0) {
            func_8004EE58();
        }
    }
}
