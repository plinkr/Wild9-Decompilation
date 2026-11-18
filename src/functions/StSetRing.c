// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_cdrom.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
void StSetRing(u32* ring_addr, u32 ring_size) {
    D_80080F3C = ring_addr;
    D_800812B4 = ring_size;
    StClearRing();
}
