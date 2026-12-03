// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Rotates vec about the x axis.
void func_80022708(s32* vec, s16 angle) {
    s32 sc;
    s32 s;
    s32 c;
    s32 yc;
    s32 ys;
    s32 zc;
    s32 zs;

    sc = D_8006FE08[angle & 0xFFF];
    s = sc >> 16;
    c = (s16)sc;
    yc = vec[1] * c;
    ys = vec[1] * s;
    zc = vec[2] * c;
    zs = vec[2] * s;
    vec[2] = (ys + zc) >> 12;
    vec[1] = (yc - zs) >> 12;
}
