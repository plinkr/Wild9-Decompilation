// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padmain.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "functions.h"
#include "globals.h"

void _padStartCom(void) {
    D_80076464 = 0;
    EnterCriticalSection();
    SysDeqIntRP(2, &D_8007AB00);
    SysEnqIntRP(2, &D_8007AB00);
    D_8007648C->stat = ~1;
    D_8007648C->mask |= 1;
    ChangeClearRCnt(3, 0);
    ExitCriticalSection();
    D_80076430(&D_80076460[0]);
    D_80076430(&D_80076460[1]);
    D_8007AB10[0] = D_8007AB10[1] = 0;
    D_80076464 = 1;
}
