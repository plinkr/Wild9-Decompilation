// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libspu_spu_3.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
void _spu_Fw1ts(void) {
    volatile s32 i;
    volatile s32 t;

    t = 13;
    for (i = 0; i < 60; i++) {
        t *= 13;
    }
}
