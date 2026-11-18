// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libspu_spu_3.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
u32 _spu_Fw(u8* addr, u32 size) {
    if (D_80075E84 == 0) {
        _spu_t(2, D_80075E80 << D_80075E90);
        _spu_t(1);
        _spu_t(3, addr, size);
    } else {
        func_8005D6B4(addr, size);
    }
    return size;
}
