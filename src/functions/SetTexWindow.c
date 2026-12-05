// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/gpu/sys.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "functions.h"

void SetTexWindow(DR_TWIN* p, RECT* tw) {
    setlen(p, 2);
    p->code[0] = func_8005B50C(tw);
    p->code[1] = 0;
}
