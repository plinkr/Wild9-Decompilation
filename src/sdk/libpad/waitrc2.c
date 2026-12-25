// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBPAD WAITRC2.OBJ.
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_waitrc2.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

// Not static: the PsyQ signatures list both as external symbols.
u32 _waitTime;
u32 _startTime;

// Starts a wait of `wait` ticks of the system clock / 8, timed on root
// counter 2.
void setRC2wait(u32 wait) {
    _waitTime = wait;
    _startTime = RCNT2_COUNT;
}

// Returns 1 once the root counter 2 wait started by setRC2wait is over.
s32 chkRC2wait(void) {
    u32 now = RCNT2_COUNT;

    if (now < _startTime) {
        if (RCNT2_TARGET != 0) {
            now += RCNT2_TARGET;
        } else {
            now += 0x10000;
        }
    }
    if (RCNT2_MODE & RCNT2_MODE_CLOCK_DIV8) {
        return now - _startTime >= _waitTime;
    }
    return (now - _startTime) / 8 >= _waitTime;
}
