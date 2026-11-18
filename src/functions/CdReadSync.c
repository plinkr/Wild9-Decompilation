// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/cd/cdread.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 CdReadSync(s32 mode, u8* result) {
    s32 n;

    while (1) {
        n = -1;
        if (VSync(-1) <= D_80076318.start_time + 1200) {
            if (D_80076318.remaining < 0 ||
                VSync(-1) > D_80076318.start_time2 + 60) {
                func_80063304(1);
                n = D_80076318.num_sectors;
            } else {
                n = D_80076318.remaining;
            }
        }
        if (mode != 0 || n <= 0) {
            CdReady(1, result);
            return n;
        }
    }
}
