// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libspu_spu_3.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
void _spu_FsetPCR(s32 flag) {
    *D_80075E78 &= 0xFFF8FFFF;
    if (flag != 0) {
        *D_80075E78 |= 0x30000;
    } else {
        *D_80075E78 |= 0x50000;
    }
}
