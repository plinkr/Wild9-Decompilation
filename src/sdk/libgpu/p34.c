// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBGPU P34.OBJ.
// Ported from psy-q-decomp src/gpu/prim.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

void SetDrawMove(DR_MOVE* p, RECT* rect, s32 x, s32 y) {
    s32 len = 5;

    if (!rect->w || !rect->h) {
        len = 0;
    }
    setlen(p, len);
    p->code[0] = 0x01000000;
    p->code[1] = 0x80000000;
    p->code[2] = LOW(rect->x);
    p->code[3] = (y << 16) | (x & 0xFFFF);
    p->code[4] = LOW(rect->w);
}
