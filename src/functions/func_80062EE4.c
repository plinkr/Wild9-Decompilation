// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_iso9660.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
s32 func_80062EE4(s32 sectors, s32 lba, u8* buf) {
    CdlLOC pos;

    CdIntToPos(lba, &pos);
    CdControl(2, (u8*)&pos, 0);
    CdRead(sectors, (u32*)buf, 0x80);
    return CdReadSync(0, 0) == 0;
}
