// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/press/libpress.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"

s32 DecDCToutSync(s32 mode) {
    s32 result;

    if (mode == 0) {
        result = func_80067D68();
    } else {
        result = (func_80067DFC() >> 24) & 1;
    }
    return result;
}
