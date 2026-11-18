// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/press/libpress.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_80067D68(void) {
    volatile s32 retries = 0x100000;

    while (*D_800765F8 & 0x01000000) {
        if (--retries == -1) {
            func_80067E14(D_80069D64);
            return -1;
        }
    }
    return 0;
}
