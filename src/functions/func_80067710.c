// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padseqd.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

s32 func_80067710(PadInfo* p) {
    if (p->cur_ex_id == 0 || p->seq != 0xFF) {
        return 1;
    }
    return 0;
}
