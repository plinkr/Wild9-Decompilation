// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/gte/ratan.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

// Returns atan2(dx, dy) in 4096ths of a turn (0 along +dy); D_800755D8 is the
// arctangent table of RATAN.OBJ.
s32 ratan2(s32 dx, s32 dy) {
    s32 ret;
    s32 flag0;
    s32 flag1;
    s32 lookup;

    flag0 = 0;
    flag1 = 0;
    if (dy < 0) {
        flag0 = 1;
        dy = -dy;
    }
    if (dx < 0) {
        flag1 = 1;
        dx = -dx;
    }
    if ((dy == 0) && (dx == 0)) {
        return 0;
    }
    if (dx < dy) {
        if (dx & 0x7FE00000) {
            lookup = (dx / (dy >> 10));
        } else {
            lookup = ((dx << 10) / dy);
        }
        ret = D_800755D8[lookup];
    } else {
        if (dy & 0x7FE00000) {
            lookup = (dy / (dx >> 10));
        } else {
            lookup = ((dy << 10) / dx);
        }
        ret = 0x400 - D_800755D8[lookup];
    }
    if (flag0) {
        ret = 0x800 - ret;
    }
    if (flag1) {
        ret = -ret;
    }
    return ret;
}
