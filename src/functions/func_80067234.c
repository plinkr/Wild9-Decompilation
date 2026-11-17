// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padportd.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

PadInfo* func_80067234(s32 port) {
    PadInfo* p = D_8007ABC0;

    if (port & 0xF0) {
        p++;
    }
    return p;
}
