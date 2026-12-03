// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// Copies the translation of `key` into `m`.
// !FAKE: the ROM uses $t0-$t2 (like its hand-written neighbours
// func_80024328 / func_80024398); GCC picks $v0/$v1/$a0 unless pinned.
void func_8002455C(
    func_8002461C_Key* key, func_8002461C_Key* unused, MATRIX* m) {
    register s32 x asm("t0") = key->unkA[0];
    register s32 y asm("t1") = key->unkA[1];
    register s32 z asm("t2") = key->unkA[2];

    m->t[0] = x;
    m->t[1] = y;
    m->t[2] = z;
}
