// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/cd/event.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 CdInit(void) {
    s32 i = 4;

    while (CdReset(1) != 1) {
        if (--i == -1) {
            printf(D_80069838);
            return 0;
        }
    }
    CdSyncCallback(func_8006067C);
    CdReadyCallback(func_800606A4);
    CdReadCallback(func_800606CC);
    CdReadMode(0);
    return 1;
}
