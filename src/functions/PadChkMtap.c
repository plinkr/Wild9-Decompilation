// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padentry_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Returns whether a multitap is connected to `port`.
 */
s32 PadChkMtap(s32 port) {
    if (D_80076478 != 0) {
        return D_80076460[port >> 4].cur_id == 8;
    }
    return 0;
}
