// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/cd/cdread.c (its 4.0 branch)
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "functions.h"
#include "globals.h"

void CdReadBreak(void) {
    if (D_80076318.read_mode & 1) {
        CdDataSync(0);
    }
    D_80076318.remaining = 0;
    CdSyncCallback(D_80076318.sync_callback);
    CdReadyCallback(D_80076318.ready_callback);
    if (D_80076318.read_mode & 1) {
        CdDataCallback(D_80076318.data_callback);
    }
    CdControlF(CdlPause, 0);
}
