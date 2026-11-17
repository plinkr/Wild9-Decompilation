// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padmain.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Switches communication on or off per port and returns the previous setting.
 */
u32 PadEnableCom(u32 mode) {
    u32 old = (D_80076480 << 1) | (D_8007647C == 0);

    if (old == mode) {
        return old;
    }
    D_80076464 = 0;
    if (mode & 1) {
        D_8007647C = 0;
        if (D_8007AB10[0] >= 150) {
            D_80076430(&D_80076460[0]);
        }
        D_8007AB10[0] = 0;
    } else {
        D_8007647C = 1;
    }
    if (mode & 2) {
        D_80076480 = 1;
        if (D_8007AB10[1] >= 150) {
            D_80076430(&D_80076460[1]);
        }
        D_8007AB10[1] = 0;
    } else {
        D_80076480 = 0;
    }
    D_80076464 = 1;
    return old;
}
