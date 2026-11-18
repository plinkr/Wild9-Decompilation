// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libapi_pad_4.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
static inline void pad_wait(volatile s32 n) {
    while (--n != -1) {
    }
}

s32 func_8005FEDC(void) {
    D_80075F48[5] = 0;
    pad_wait(10);
    return 0;
}
