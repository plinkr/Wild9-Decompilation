// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// !FAKE: the ROM uses the trapping `add`, which GCC never emits for C
// arithmetic, so the sum is written as inline asm.
#define ADD(d, s) __asm__ volatile("add %0,%1,%2" : "=r"(d) : "r"(d), "r"(s))

// Adds row `n` of the compressed rotations of `a` and `b` and stores the sums
// scaled by 16 (the average, at 32 per unit) into `m`.
#define SUM_GROUP(n)                                                           \
    t0 = a->unk1[n * 3];                                                       \
    t1 = a->unk1[n * 3 + 1];                                                   \
    t2 = a->unk1[n * 3 + 2];                                                   \
    t3 = b->unk1[n * 3];                                                       \
    t4 = b->unk1[n * 3 + 1];                                                   \
    t5 = b->unk1[n * 3 + 2];                                                   \
    ADD(t0, t3);                                                               \
    ADD(t1, t4);                                                               \
    ADD(t2, t5);                                                               \
    t0 *= 16;                                                                  \
    t1 *= 16;                                                                  \
    t2 *= 16;                                                                  \
    m->m[n][0] = t0;                                                           \
    m->m[n][1] = t1;                                                           \
    m->m[n][2] = t2

void func_80024398(func_8002461C_Key* a, func_8002461C_Key* b, MATRIX* m) {
    register s32 t0 asm("t0");
    register s32 t1 asm("t1");
    register s32 t2 asm("t2");
    register s32 t3 asm("t3");
    register s32 t4 asm("t4");
    register s32 t5 asm("t5");

    SUM_GROUP(0);
    SUM_GROUP(1);
    SUM_GROUP(2);
}
