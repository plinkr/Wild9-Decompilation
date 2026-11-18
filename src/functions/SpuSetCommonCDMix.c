// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libspu_s_sccm.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
void SpuSetCommonCDMix(s32 cd_mix) {
    if (cd_mix == 0) {
        D_80075E68->rxx.spucnt &= ~1;
    } else {
        D_80075E68->rxx.spucnt |= 1;
    }
}
