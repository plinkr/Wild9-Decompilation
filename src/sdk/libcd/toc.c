// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBCD TOC.OBJ.
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libcd_toc_1.c
// and libcd_toc_2.c (MIT, (c) 2026 Bash Alarmist), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 CdGetToc(CdlLOC* loc) { return CdGetToc2(1, loc); }

s32 CdGetToc2(s32 session, CdlLOC* loc) {
    u8 param[4];
    u8 result[8];
    CdlCB oldCb;
    s32 first;
    s32 last;
    s32 track;
    s32 i;
    s32 ntoc;

    //! @bug session is not used, and nothing sends this parameter. The game
    //! only asks for session 1.
    param[0] = 1;
    oldCb = CdSyncCallback(NULL);
    if (!CdControlB(CdlGetTN, NULL, result)) {
        goto error;
    }
    first = btoi(result[1]);
    last = btoi(result[2]);
    if (CD_debug >= 2) {
        printf("track=%d,%d\n", first, last);
    }
    param[0] = 0;
    if (!CdControlB(CdlGetTD, param, result)) {
        goto error;
    }
    loc->minute = result[1];
    loc->second = result[2];
    loc->sector = 0;
    for (i = 1, track = first; track <= last; i++, track++) {
        param[0] = (track / 10) * 16 + (track % 10);
        if (!CdControlB(CdlGetTD, param, result)) {
            goto error;
        }
        loc[i].minute = result[1];
        loc[i].second = result[2];
        loc[i].sector = 0;
    }
    ntoc = i - 1;
    if (CD_debug >= 2) {
        for (i = 0; i <= ntoc; i++) {
            printf("CdGetToc2: %02x:%02x:00\n", loc[i].minute, loc[i].second);
        }
    }
    CdSyncCallback(oldCb);
    return ntoc;
error:
    if (CD_debug) {
        printf("CdGetToc2: error\n");
    }
    CdSyncCallback(oldCb);
    return 0;
}
