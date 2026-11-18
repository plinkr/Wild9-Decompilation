// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libapi_counter_2.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 StartRCnt(u32 spec) {
    s32 i = spec & 0xFFFF;

    D_800741B8[1] |= D_800741C0[i];
    return i < 3;
}
