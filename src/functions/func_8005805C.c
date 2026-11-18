// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libetc_intr_vb_2.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
void func_8005805C(void) {
    s32 i;

    D_80075318++;
    for (i = 0; i < 8; i++) {
        if (D_800752F8[i] != 0) {
            D_800752F8[i]();
        }
    }
}
