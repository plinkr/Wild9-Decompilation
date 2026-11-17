// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padmain.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_80064DC4(void) {
    if (D_80076490->ctrl & 2) {
        D_80076490->ctrl = 0;
        return 0;
    }
    D_80076494 = 1;
    if (D_8007647C != 0) {
        if (D_8007AB10[0] < 150) {
            D_8007AB10[0]++;
        }
    }
    if (D_80076480 == 0) {
        if (D_8007AB10[1] < 150) {
            D_8007AB10[1]++;
        }
    }
    if (D_80076464 != 0) {
        if (D_8007647C <= D_80076480) {
            D_80076470 = 0;
            D_8007646C = D_8007647C;
            if (_padInitSioMode(&D_80076460[D_8007646C]) == 0) {
                D_8007642C(0xFFFF);
            }
            D_80076474 = 0;
            while (D_8007646C <= D_80076480) {
                func_800653AC(&D_80076460[D_8007646C]);
            }
            D_80076490->baud = 0x88;
        }
    }
    return 0;
}
