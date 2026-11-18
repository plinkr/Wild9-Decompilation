// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/cd/c_003.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

void StUnSetRing(void) {
    EnterCriticalSection();
    if (D_80076010 == 1) {
        DsDataCallback(0);
        DsReadyCallback(0);
    } else {
        CdDataCallback(0);
        CdReadyCallback(0);
    }
    *(volatile u8*)D_80076364 = 0;
    *(volatile u8*)D_80076370 = 0;
    ExitCriticalSection();
}
