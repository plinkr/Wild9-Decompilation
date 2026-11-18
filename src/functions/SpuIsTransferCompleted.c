// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libspu_s_itc.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 SpuIsTransferCompleted(s32 flag) {
    s32 ev;

    if (D_80075DF8 == 1 || D_80075E9C == 1) {
        return 1;
    }
    ev = TestEvent(D_80075DF0);
    if (flag == 1) {
        if (ev == 0) {
            do {
            } while (TestEvent(D_80075DF0) == 0);
        }
        ev = 1;
        D_80075E9C = ev;
        return ev;
    }
    if (ev == 1) {
        D_80075E9C = ev;
    }
    return ev;
}
