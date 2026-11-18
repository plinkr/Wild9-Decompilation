// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/cd/cdread.c (its 4.0 branch)
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "functions.h"
#include "globals.h"

void func_80063238(void) {
    D_80076318.cur_buf += D_80076318.size;
    D_80076318.remaining--;
    D_80076318.pos++;
    if (D_80076318.remaining == 0) {
        CdSyncCallback(D_80076318.sync_callback);
        CdReadyCallback(D_80076318.ready_callback);
        if (D_80076318.read_mode & 1) {
            CdDataCallback(D_80076318.data_callback);
        }
        CdControlF(CdlPause, 0);
        if (D_80076314 != 0) {
            D_80076314(CdlComplete, D_80076318.result);
        }
    }
}
