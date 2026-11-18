// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/gpu/sys.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"

void SetDrawMode(DR_MODE* p, s32 dfe, s32 dtd, s32 tpage, RECT* tw) {
    ((P_TAG*)p)->len = 2;
    p->code[0] = func_8005B3A0(dfe, dtd, (u16)tpage);
    p->code[1] = func_8005B50C(tw);
}
