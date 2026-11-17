// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padentry_2.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Sets where each actuator's parameter sits in the transmit buffer.
 */
s32 PadSetActAlign(s32 port, u8* data) {
    return _padSetActAlign(D_80076440(port), data);
}
