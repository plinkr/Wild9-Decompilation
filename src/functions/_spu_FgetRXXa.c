// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libspu_spu_3.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 _spu_FgetRXXa(s32 offset, s32 mode) {
    u16 value = D_80075E68->raw[offset];

    if (mode == -1) {
        return value;
    }
    return value << D_80075E90;
}
