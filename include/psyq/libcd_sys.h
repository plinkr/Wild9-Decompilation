// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_sys_6.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#ifndef WILD9_PSYQ_LIBCD_SYS_H
#define WILD9_PSYQ_LIBCD_SYS_H

#include "types.h"
#include "functions.h"
#include "globals.h"

// The command issue SYS.OBJ inlines into CdControl, CdControlF and
// CdControlB: up to four tries, each preceded by CdlNop when the lid is open
// and by CdlSetloc for the commands that take a position.
static inline s32 cd_cw(u8 com, u8* param, u8* result, s32 arg3) {
    CdlCB old = D_80075FEC;
    s32 count;

    for (count = 3; count != -1; count--) {
        D_80075FEC = 0;
        if (com != 1 && (D_80075FFC & 0x10)) {
            CD_cw(1, 0, 0, 0);
        }
        if (param == 0 || D_80075F64[com] == 0 || !CD_cw(2, param, result, 0)) {
            D_80075FEC = old;
            if (!CD_cw(com, param, result, arg3)) {
                return 0;
            }
        }
    }
    D_80075FEC = old;
    return -1;
}

#endif
