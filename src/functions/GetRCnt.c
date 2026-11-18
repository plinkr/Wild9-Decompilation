// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libapi_counter_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 GetRCnt(u32 spec) {
    s32 i = spec & 0xFFFF;

    if (i >= 3) {
        return 0;
    }
    return D_800741BC[i].rootCounter;
}
