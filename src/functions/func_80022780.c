// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Rotates vec about the y axis.
void func_80022780(s32* vec, s16 angle) {
    s32 sc;
    s32 s;
    s32 c;
    s32 xc;
    s32 zc;
    s32 xs;
    s32 zs;

    sc = D_8006FE08[angle & 0xFFF];
    s = sc >> 16;
    c = (s16)sc;
    xc = vec[0] * c;
    zc = vec[2] * c;
    xs = vec[0] * s;
    zs = vec[2] * s;
    vec[2] = (zc - xs) >> 12;
    vec[0] = (xc + zs) >> 12;
}
