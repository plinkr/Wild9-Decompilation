// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libspu_spu_2.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
void _spu_FiDMA(void) {
    u32 i;

    if (D_80075EB8 == 0) {
        _spu_Fw1ts();
    }
    D_80075E68->rxx.spucnt &= 0xFFCF;
    i = 0;
    while (D_80075E68->rxx.spucnt & 0x30) {
        if (++i > 0xF00) {
            break;
        }
    }
    if (D_80075EA0) {
        D_80075EA0();
        return;
    }
    DeliverEvent(0xF0000009, 0x20);
}
