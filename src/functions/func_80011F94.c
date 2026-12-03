// SPDX-License-Identifier: AGPL-3.0-or-later
// https://decomp.me/scratch/BggKS

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_80011F94(void) {
    D_8007B350_Type* base = &D_8007B350.vars;
    register s32 flags asm("v0");
    s32 original;

    original = base->unk308;
    if (original & 2) {
        flags = original & ~2;
        base->unk308 = flags;
        if (flags == 0) {
            func_8004EF08();
        }
    }
}
