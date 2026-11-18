// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/cd/cdread.c (its 4.0 branch)
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_80063304(s32 retry) {
    u8 param;
    u8 mode;

    CdSyncCallback(0);
    CdReadyCallback(0);
    if (D_80076318.read_mode & 1) {
        CdDataCallback(0);
    }
    if (CdStatus() & CdlStatShellOpen) {
        if ((VSync(-1) & 0x3F) == 0) {
            puts(D_80069CC0);
        }
        CdControlF(CdlNop, 0);
        D_80076318.start_time = VSync(-1);
        D_80076318.remaining = -1;
        return D_80076318.remaining;
    }
    if (retry) {
        puts(D_80069CD8);
        CdControl(CdlPause, 0, 0);
        if (CdControl(CdlSetloc, CdLastPos(), 0) == 0) {
            D_80076318.remaining = -1;
            return D_80076318.remaining;
        }
    }
    CdFlush();
    param = mode = D_80076318.mode;
    if (mode != CdMode() || retry) {
        if (CdControl(CdlSetmode, &param, 0) == 0) {
            return D_80076318.remaining = -1;
        }
    }
    D_80076318.pos = CdPosToInt(CdLastPos());
    CdReadyCallback(func_80062FD8);
    if (D_80076318.read_mode & 1) {
        CdDataCallback(func_80063238);
    }
    D_80076318.cur_buf = D_80076318.buf;
    CdControlF(CdlReadN, 0);
    D_80076318.remaining = D_80076318.num_sectors;
    D_80076318.start_time2 = VSync(-1);
    return D_80076318.remaining;
}
