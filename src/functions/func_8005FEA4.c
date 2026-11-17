// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

s32 func_8005FEA4(void) {
    EnterCriticalSection();
    SysDeqIntRP(1, &D_80078660);
    ExitCriticalSection();
    return 1;
}
