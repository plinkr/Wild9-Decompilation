// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padportd.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_80066DC0(s32 result) {
    PadInfo* p;
    s32 done;

    do {
        p = &D_8007ABC0[D_8007646C];
        if (result != -9) {
            if (result == 0) {
                D_80076484[D_8007646C] = 0;
            } else {
                _dirFailAuto(p, result);
                func_80066EB4(p);
            }
        }
        D_80076470 = 0;
        D_800764C4->ctrl = 0;
        D_8007646C++;
        done = (D_8007646C > D_80076480)
                   ? 1
                   : _padInitSioMode(&D_8007ABC0[D_8007646C]);
        result = 0xFFFF;
    } while (done == 0);
}
