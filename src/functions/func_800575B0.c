// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/api/gnu/first.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "psyq/libapi_first.h"

/**
 * The firstfile handler firstfile installs: restores the device's own handler
 * and calls it, with a file descriptor of 0 turned into 1.
 */
s32 func_800575B0(s32* fd, s32 arg1, s32 arg2) {
    if (*fd == 0) {
        *fd = 1;
    }
    set_firstfile(D_800784B8, D_800784B0);
    return D_800784B0(fd, arg1, arg2);
}
