// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padentry_2.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Switches the controller on `port` to mode `offs`; `lock` sets whether its
 * mode button stays usable.
 */
s32 PadSetMainMode(s32 port, s32 offs, s32 lock) {
    return _padSetMainMode(D_80076440(port), offs, lock);
}
