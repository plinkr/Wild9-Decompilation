// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libspu_spu_3.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 _spu_FsetRXXa(s32 offset, u32 unit) {
    u16 value;

    if (D_80075E8C != 0 && (unit % D_80075E94) != 0) {
        unit += D_80075E94;
        unit &= ~D_80075E98;
    }
    value = unit >> D_80075E90;

    switch (offset) {
    case -1:
        return value;
    case -2:
        return unit;
    default:
        D_80075E68->raw[offset] = value;
        return unit;
    }
}
