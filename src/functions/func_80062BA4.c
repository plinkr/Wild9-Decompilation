// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_iso9660.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 func_80062BA4(s32 arg0, char* arg1) {
    s32 i;

    for (i = 0; i < 128; i++) {
        if (D_80078CE0[i].parent == 0) {
            return -1;
        }
        if (D_80078CE0[i].parent != arg0) {
            continue;
        }
        if (strcmp(arg1, D_80078CE0[i].name) == 0) {
            return i + 1;
        }
    }
    return -1;
}
