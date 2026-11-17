// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padportd.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_800671FC(PadInfo* p) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (p == &D_8007ABC0[i]) {
            return (i + 1) << 4;
        }
    }
    return 0xFF;
}
