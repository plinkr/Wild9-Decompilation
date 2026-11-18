// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libspu_s_ini_2.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "functions.h"
#include "globals.h"
void SpuStart(void) {
    if (D_80075E58 == 0) {
        D_80075E58 = 1;
        EnterCriticalSection();
        _SpuDataCallback(_spu_FiDMA);
        D_80075DF0 = OpenEvent(0xF0000009, 0x20, 0x2000, 0);
        EnableEvent(D_80075DF0);
        ExitCriticalSection();
    }
}
