// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "gte.h"

// Multiplies `m` on the right by a rotation about x (mode 1) or z (mode 2) by
// angle `a`, or by a scale of x and y (mode 3: `a`, `a`; mode 4: `a`, `b`)
// that zeroes the third column. The GTE computes one column per pass.
void func_800268E0(MATRIX* m, s32 mode, s32 a, s32 b) {
    SVECTOR v;
    s32 sine;
    s32 cosine;
    s32 entry;

    gte_SetRotMatrix(m);
    sine = 0;
    cosine = 0;
    if (mode == 1 || mode == 2) {
        entry = D_8006FE08[a & 0xFFF];
        sine = entry >> 16;
        cosine = (s16)entry;
    }

    switch (mode) {
    case 1:
        v.vx = 0x1000;
        v.vy = 0;
        v.vz = 0;
        break;
    case 2:
        v.vx = cosine;
        v.vy = sine;
        v.vz = 0;
        break;
    case 3:
    case 4:
        v.vx = a;
        v.vy = 0;
        v.vz = 0;
        break;
    }
    gte_ldv0(&v);
    gte_rtv0();

    switch (mode) {
    case 1:
        v.vx = 0;
        v.vy = cosine;
        v.vz = sine;
        break;
    case 2:
        v.vx = -sine;
        v.vy = cosine;
        v.vz = 0;
        break;
    case 3:
        v.vx = 0;
        v.vy = a;
        v.vz = 0;
        break;
    case 4:
        v.vx = 0;
        v.vy = b;
        v.vz = 0;
        break;
    }
    gte_stclmv(&m->m[0][0]);
    gte_ldv0(&v);
    gte_rtv0();

    switch (mode) {
    case 1:
        v.vx = 0;
        v.vy = -sine;
        v.vz = cosine;
        break;
    case 2:
        v.vx = 0;
        v.vy = 0;
        v.vz = 0x1000;
        break;
    case 3:
    case 4:
        v.vx = 0;
        v.vy = 0;
        v.vz = 0;
        break;
    }
    gte_stclmv(&m->m[0][1]);
    gte_ldv0(&v);
    gte_rtv0();
    gte_stclmv(&m->m[0][2]);
}
