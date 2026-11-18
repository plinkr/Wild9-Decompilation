// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libspu_s_stsa.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
u32 SpuSetTransferStartAddr(u32 addr) {
    if (addr < 0x1010 || addr > 0x7FFF8) {
        return 0;
    }
    D_80075E80 = _spu_FsetRXXa(-1, addr);
    return D_80075E80 << D_80075E90;
}
