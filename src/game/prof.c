// SPDX-License-Identifier: AGPL-3.0-or-later
// The prof module (ProfTimerInit to ProfTimerElapsed): see prof.h.

#include "types.h"
#include "functions.h"
#include "prof.h"
#include "psyq/libapi.h"

s32 ProfTimerInit(void) {
    SetRCnt(RCntCNT1, 0xFFFF, RCntMdNOINTR);
    StartRCnt(RCntCNT1);
    return 0;
}

s32 ProfTimerStart(void) { return GetRCnt(RCntCNT1) * 64; }

s32 ProfTimerElapsed(s32 start) {
    // The elapsed time reuses the parameter: the ROM keeps both in $s0.
    start = GetRCnt(RCntCNT1) * 64 - start;
    // The counter has 16 bits.
    if (start < 0) {
        start += 0x10000 * 64;
    }
    return start;
}
