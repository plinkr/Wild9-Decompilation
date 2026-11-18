// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/cd/cdread.c (its 4.0 branch)
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_80062FD8(u8 intr, u8* result) {
    u32 buf[3];

    D_80076318.result = result;
    if (intr == CdlDataReady) {
        if (D_80076318.remaining > 0) {
            if (D_80076318.size == 0x200) {
                if (D_80076318.read_mode & 1) {
                    CdDataCallback(0);
                    CdGetSector2((u8*)buf, 3);
                    CdDataSync(0);
                    CdDataCallback(func_80063238);
                } else {
                    CdGetSector((u8*)buf, 3);
                }
                if (CdPosToInt((CdlLOC*)buf) != D_80076318.pos) {
                    puts(D_80069CA8);
                    D_80076318.remaining = -1;
                }
            }
            if (D_80076318.read_mode & 1) {
                CdGetSector2((u8*)D_80076318.cur_buf, D_80076318.size);
            } else {
                CdGetSector((u8*)D_80076318.cur_buf, D_80076318.size);
                D_80076318.cur_buf += D_80076318.size;
                D_80076318.remaining--;
                D_80076318.pos++;
            }
        }
    } else {
        D_80076318.remaining = -1;
    }
    D_80076318.start_time2 = VSync(-1);
    if (D_80076318.remaining < 0) {
        func_80063304(1);
    }
    if (VSync(-1) > D_80076318.start_time + 1200) {
        D_80076318.remaining = -1;
    }
    if (D_80076318.remaining == 0 || VSync(-1) > D_80076318.start_time + 1200) {
        CdSyncCallback(D_80076318.sync_callback);
        CdReadyCallback(D_80076318.ready_callback);
        if (D_80076318.read_mode & 1) {
            CdDataCallback(D_80076318.data_callback);
        }
        CdControlF(CdlPause, 0);
        if (D_80076314) {
            D_80076314(
                D_80076318.remaining == 0 ? CdlComplete : CdlDiskError, result);
        }
    }
}
