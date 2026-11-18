// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_sys_4.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
char* CdComstr(u8 com) {
    if (com > 0x1B) {
        return (char*)D_80069858;
    }
    return D_80076014[com];
}
