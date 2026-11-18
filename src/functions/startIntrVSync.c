// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/etc/intr_vb.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

void* startIntrVSync(void) {
    *D_8007531C = 0x107;
    D_80075318 = 0;
    func_800580F4((s32*)D_800752F8, 8);
    InterruptCallback(0, func_8005805C);
    return func_800580C8;
}
