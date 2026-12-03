// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// Expands the compressed rotation of `key` (nine signed bytes scaled by 32)
// into `m`. The ROM reads like hand-written code: fixed $t0-$t8 registers and
// shifts interleaved with stores in groups of three.
// !FAKE: the pinned registers and the empty asm barriers reproduce that
// layout; without the barriers GCC hoists all nine shifts above the stores.
void func_80024328(
    func_8002461C_Key* key, func_8002461C_Key* unused, MATRIX* m) {
    register s32 t0 asm("t0") = key->unk1[0];
    register s32 t1 asm("t1") = key->unk1[1];
    register s32 t2 asm("t2") = key->unk1[2];
    register s32 t3 asm("t3") = key->unk1[3];
    register s32 t4 asm("t4") = key->unk1[4];
    register s32 t5 asm("t5") = key->unk1[5];
    register s32 t6 asm("t6") = key->unk1[6];
    register s32 t7 asm("t7") = key->unk1[7];
    register s32 t8 asm("t8") = key->unk1[8];

    t0 *= 32;
    t1 *= 32;
    t2 *= 32;
    __asm__ volatile("");
    m->m[0][0] = t0;
    m->m[0][1] = t1;
    m->m[0][2] = t2;
    __asm__ volatile("");
    t3 *= 32;
    t4 *= 32;
    t5 *= 32;
    __asm__ volatile("");
    m->m[1][1] = t4;
    m->m[1][2] = t5;
    m->m[1][0] = t3;
    __asm__ volatile("");
    t6 *= 32;
    t7 *= 32;
    t8 *= 32;
    __asm__ volatile("");
    m->m[2][0] = t6;
    m->m[2][1] = t7;
    m->m[2][2] = t8;
}
