// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "gte.h"

// func_8001AE48 with the GTE light matrix, which the caller loaded, in place
// of m0's rotation: out = L * m1, translation L * m1->t + m0->t.
void func_8001AC14(MATRIX* m0, MATRIX* m1, MATRIX* out) {
    VECTOR hi;
    VECTOR lo;
    SVECTOR col;

    col.vx = m1->m[0][0];
    col.vy = m1->m[1][0];
    col.vz = m1->m[2][0];
    gte_ldv0(&col);
    gte_llv0();
    col.vx = m1->m[0][1];
    col.vy = m1->m[1][1];
    col.vz = m1->m[2][1];
    gte_stclmv(&out->m[0][0]);
    gte_ldv0(&col);
    gte_llv0();
    col.vx = m1->m[0][2];
    col.vy = m1->m[1][2];
    col.vz = m1->m[2][2];
    gte_stclmv(&out->m[0][1]);
    gte_ldv0(&col);
    gte_llv0();
    hi.vx = m1->t[0] >> 15;
    hi.vy = m1->t[1] >> 15;
    hi.vz = m1->t[2] >> 15;
    gte_stclmv(&out->m[0][2]);
    gte_ldlvl(&hi);
    gte_llir_sf0();
    lo.vx = m1->t[0] & 0x7FFF;
    lo.vy = m1->t[1] & 0x7FFF;
    lo.vz = m1->t[2] & 0x7FFF;
    gte_stlvnl(&hi);
    gte_ldlvl(&lo);
    gte_llir();
    hi.vx <<= 3;
    hi.vy <<= 3;
    hi.vz <<= 3;
    gte_stlvnl(&lo);
    out->t[0] = hi.vx + lo.vx + m0->t[0];
    out->t[1] = hi.vy + lo.vy + m0->t[1];
    out->t[2] = hi.vz + lo.vz + m0->t[2];
}
