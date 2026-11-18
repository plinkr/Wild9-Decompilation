// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_toc_2.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 CdGetToc2(s32 session, CdlLOC* loc) {
    u8 param[4];
    u8 result[8];
    CdlCB old_cb;
    s32 track_first;
    s32 track_last;
    s32 track;
    s32 i;
    s32 ntoc;

    param[0] = 1;
    old_cb = CdSyncCallback(0);
    if (!CdControlB(0x13, 0, result)) {
        goto error;
    }
    track_first = (result[1] / 16) * 10 + (result[1] % 16);
    track_last = (result[2] / 16) * 10 + (result[2] % 16);
    if (D_80075FF8 >= 2) {
        printf(D_800697F8, track_first, track_last);
    }
    param[0] = 0;
    if (!CdControlB(0x14, param, result)) {
        goto error;
    }
    loc->minute = result[1];
    loc->second = result[2];
    loc->sector = 0;
    for (i = 1, track = track_first; track <= track_last; i++, track++) {
        param[0] = (track / 10) * 16 + (track % 10);
        if (!CdControlB(0x14, param, result)) {
            goto error;
        }
        loc[i].minute = result[1];
        loc[i].second = result[2];
        loc[i].sector = 0;
    }
    ntoc = i - 1;
    if (D_80075FF8 >= 2) {
        for (i = 0; i <= ntoc; i++) {
            printf(D_80069808, loc[i].minute, loc[i].second);
        }
    }
    CdSyncCallback(old_cb);
    return ntoc;
error:
    if (D_80075FF8) {
        printf(D_80069824);
    }
    CdSyncCallback(old_cb);
    return 0;
}
