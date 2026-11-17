// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padmain.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "functions.h"
#include "globals.h"

/**
 * Fills the kernel interrupt queue entry used by _padStartCom.
 */
void _padSetVsyncParam(void) {
    D_8007AB00.func2 = func_80064DC4;
    D_8007AB00.func1 = func_80064D5C;
    D_8007AB00.next = 0;
    D_8007AB00.unk_0c = 0;
}
