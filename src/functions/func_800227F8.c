// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Rotates vec about the z axis.
void func_800227F8(s32* vec, s16 angle) {
    s32 sc;
    s32 s;
    s32 c;
    s32 xc;
    s32 xs;
    s32 yc;
    s32 ys;

    sc = D_8006FE08[angle & 0xFFF];
    s = sc >> 16;
    c = (s16)sc;
    xc = vec[0] * c;
    xs = vec[0] * s;
    yc = vec[1] * c;
    ys = vec[1] * s;
    vec[1] = (xs + yc) >> 12;
    vec[0] = (xc - ys) >> 12;
}
