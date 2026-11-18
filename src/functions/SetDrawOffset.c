// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
void SetDrawOffset(DR_OFFSET* p, u16* ofs) {
    ((P_TAG*)p)->len = 2;
    p->code[0] = func_8005B4F0(ofs[0], ofs[1]);
    p->code[1] = 0;
}
