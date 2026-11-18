// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/cd/cdread.c (its 4.0 branch)
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 CdRead(s32 sectors, u32* buf, s32 mode) {
    D_80076318.mode = mode;
    switch (D_80076318.mode & (CdlModeSize0 | CdlModeSize1)) {
    case 0:
        D_80076318.size = 0x200;
        break;
    case CdlModeSize1:
        D_80076318.size = 0x249;
        break;
    default:
        D_80076318.size = 0x246;
        break;
    }
    D_80076318.mode |= CdlModeSize1;
    D_80076318.buf = buf;
    D_80076318.num_sectors = sectors;
    D_80076318.sync_callback = CdSyncCallback(0);
    D_80076318.ready_callback = CdReadyCallback(0);
    if (D_80076318.read_mode & 1) {
        D_80076318.data_callback = CdDataCallback(0);
    }
    D_80076318.start_time = VSync(-1);
    // !FAKE: keeps the store out of the CdStatus call's delay slot.
    __asm__ volatile(".set noreorder\n\t.set reorder");
    if (CdStatus() & (CdlStatPlay | CdlStatSeek | CdlStatRead)) {
        CdControlB(CdlPause, 0, 0);
    }
    return func_80063304(0) > 0;
}
