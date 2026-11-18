// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/cd/cdread.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 CdReadMode(s32 mode) {
    s32 prev = D_80076318.read_mode;

    D_80076318.read_mode = mode;
    return prev;
}
