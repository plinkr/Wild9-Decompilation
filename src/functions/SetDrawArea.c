// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "functions.h"
void SetDrawArea(DR_AREA* p, RECT* r) {
    ((P_TAG*)p)->len = 2;
    p->code[0] = func_8005B3C0(r->x, r->y);
    p->code[1] = func_8005B458(r->x + r->w - 1, r->y + r->h - 1);
}
