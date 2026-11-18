// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libspu_s_ini_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
void _SpuInit(s32 bHot) {
    s32 i;

    ResetCallback();
    _spu_init(bHot);
    if (bHot == 0) {
        for (i = 0; i < 24; i++) {
            D_80075E24[i] = 0xC000;
        }
    }
    SpuStart();
    D_80075DFC = 0;
    D_80075E00 = 0;
    D_80075E08.mode = 0;
    D_80075E08.depth.left = 0;
    D_80075E08.depth.right = 0;
    D_80075E08.delay = 0;
    D_80075E08.feedback = 0;
    D_80075E04 = D_80075ED8[0];
    _spu_FsetRXX(0xD1, D_80075E04, 0);
    D_80075EC8 = 0;
    D_80075ECC = 0;
    D_80075ED0 = 0;
    D_80075DF8 = 0;
    D_80075E84 = 0;
    D_80075DF4 = 0;
    D_80075E20 = 0;
    D_80075E1C = 0;
    D_80075E54 = 0;
}
