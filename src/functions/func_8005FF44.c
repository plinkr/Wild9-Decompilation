// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/api/pad.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_8005FF44(void) {
    if ((D_80075F4C[1] & 1) == 0 || (D_80075F4C[0] & 1) == 0) {
        return 0;
    }
    return 1;
}
