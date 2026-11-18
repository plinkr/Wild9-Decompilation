// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libapi_pad_3.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
static inline void pad_set_vsync(void) {
    D_80078660.func2 = func_8005FEDC;
    D_80078660.func1 = func_8005FF44;
    D_80078660.next = 0;
    D_80078660.unk_0c = 0;
}

s32 func_8005FE2C(void) {
    EnterCriticalSection();
    pad_set_vsync();
    SysDeqIntRP(1, &D_80078660);
    SysEnqIntRP(1, &D_80078660);
    ExitCriticalSection();
    return 1;
}
