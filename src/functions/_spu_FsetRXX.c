// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libspu_spu_3.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
void _spu_FsetRXX(s32 offset, u32 value, s32 mode) {
    if (mode == 0) {
        D_80075E68->raw[offset] = value;
    } else {
        D_80075E68->raw[offset] = value >> D_80075E90;
    }
}
