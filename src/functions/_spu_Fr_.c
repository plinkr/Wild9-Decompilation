// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libspu_spu_3.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
void _spu_Fr_(s32 addr, u16 tsa, s32 blocks) {
    D_80075E68->rxx.trans_addr = tsa;
    _spu_Fw1ts();
    D_80075E68->rxx.spucnt |= 0x30;
    _spu_Fw1ts();
    func_8005DEE4();
    *D_80075E6C = addr;
    *D_80075E70 = (blocks << 16) | 0x10;
    D_80075EB8 = 1;
    *D_80075E74 = 0x01000200;
}
