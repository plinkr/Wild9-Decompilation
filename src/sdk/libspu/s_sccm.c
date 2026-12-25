// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBSPU S_SCCM.OBJ.
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libspu_s_sccm.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

void SpuSetCommonCDMix(s32 cd_mix) {
    if (cd_mix == SPU_OFF) {
        _spu_RXX->rxx.spucnt &= ~1;
    } else {
        _spu_RXX->rxx.spucnt |= 1;
    }
}
