// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBCD CDREAD.OBJ.
// Ported from psy-q-decomp src/cd/cdread.c (MIT, (c) 2024 the psy-q-decomp
// contributors), its 4.0 branch, whose code the 4.2 object has. It derives from
// Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

static void cb_data(void);
static s32 cd_read_retry(s32 retry);

static CdlCB s_CdReadCallback = NULL;
static volatile CdReadAttr s_CdReadAttr = {0};

static void cb_read(u8 intr, u8* result) {
    CdlLOC buf[3]; // the sector's header and subheader

    s_CdReadAttr.result = result;
    if (intr == CdlDataReady) {
        if (s_CdReadAttr.remaining > 0) {
            if (s_CdReadAttr.size == 0x200) {
                if (s_CdReadAttr.read_mode & 1) {
                    CdDataCallback(NULL);
                    CdGetSector2(buf, 3);
                    CdDataSync(0);
                    CdDataCallback(cb_data);
                } else {
                    CdGetSector(buf, 3);
                }
                if (CdPosToInt(buf) != s_CdReadAttr.pos) {
                    puts("CdRead: sector error\n");
                    s_CdReadAttr.remaining = -1;
                }
            }
            if (s_CdReadAttr.read_mode & 1) {
                CdGetSector2(s_CdReadAttr.cur_buf, s_CdReadAttr.size);
            } else {
                CdGetSector(s_CdReadAttr.cur_buf, s_CdReadAttr.size);
                s_CdReadAttr.cur_buf += s_CdReadAttr.size;
                s_CdReadAttr.remaining--;
                s_CdReadAttr.pos++;
            }
        }
    } else {
        s_CdReadAttr.remaining = -1;
    }
    s_CdReadAttr.start_time2 = VSync(-1);
    if (s_CdReadAttr.remaining < 0) {
        cd_read_retry(1);
    }
    if (VSync(-1) > s_CdReadAttr.start_time + 1200) {
        s_CdReadAttr.remaining = -1;
    }
    if ((s_CdReadAttr.remaining == 0) ||
        (VSync(-1) > s_CdReadAttr.start_time + 1200)) {
        CdSyncCallback(s_CdReadAttr.sync_callback);
        CdReadyCallback(s_CdReadAttr.ready_callback);
        if (s_CdReadAttr.read_mode & 1) {
            CdDataCallback(s_CdReadAttr.data_callback);
        }
        CdControlF(CdlPause, NULL);
        if (s_CdReadCallback) {
            s_CdReadCallback(
                s_CdReadAttr.remaining == 0 ? CdlComplete : CdlDiskError,
                result);
        }
    }
}

static void cb_data(void) {
    s_CdReadAttr.cur_buf += s_CdReadAttr.size;
    s_CdReadAttr.remaining--;
    s_CdReadAttr.pos++;
    if (s_CdReadAttr.remaining == 0) {
        CdSyncCallback(s_CdReadAttr.sync_callback);
        CdReadyCallback(s_CdReadAttr.ready_callback);
        if (s_CdReadAttr.read_mode & 1) {
            CdDataCallback(s_CdReadAttr.data_callback);
        }
        CdControlF(CdlPause, NULL);
        if (s_CdReadCallback) {
            s_CdReadCallback(CdlComplete, s_CdReadAttr.result);
        }
    }
}

static s32 cd_read_retry(s32 retry) {
    u8 param;

    CdSyncCallback(NULL);
    CdReadyCallback(NULL);
    if (s_CdReadAttr.read_mode & 1) {
        CdDataCallback(NULL);
    }
    if (CdStatus() & CdlStatShellOpen) {
        if ((VSync(-1) & 0x3F) == 0) {
            puts("CdRead: Shell open...\n");
        }
        CdControlF(CdlNop, NULL);
        s_CdReadAttr.start_time = VSync(-1);
        s_CdReadAttr.remaining = -1;
        return s_CdReadAttr.remaining;
    }
    if (retry) {
        puts("CdRead: retry...\n");
        CdControl(CdlPause, NULL, NULL);
        if (CdControl(CdlSetloc, CdLastPos(), NULL) == 0) {
            s_CdReadAttr.remaining = -1;
            return s_CdReadAttr.remaining;
        }
    }
    CdFlush();
    param = s_CdReadAttr.mode;
    if ((param != CdMode()) || retry) {
        if (CdControl(CdlSetmode, &param, NULL) == 0) {
            return s_CdReadAttr.remaining = -1; // two statements do not match
        }
    }
    s_CdReadAttr.pos = CdPosToInt(CdLastPos());
    CdReadyCallback(cb_read);
    if (s_CdReadAttr.read_mode & 1) {
        CdDataCallback(cb_data);
    }
    s_CdReadAttr.cur_buf = s_CdReadAttr.buf;
    CdControlF(CdlReadN, NULL);
    s_CdReadAttr.remaining = s_CdReadAttr.num_sectors;
    s_CdReadAttr.start_time2 = VSync(-1);
    return s_CdReadAttr.remaining;
}

void CdReadBreak(void) {
    if (s_CdReadAttr.read_mode & 1) {
        CdDataSync(0);
    }
    s_CdReadAttr.remaining = 0;
    CdSyncCallback(s_CdReadAttr.sync_callback);
    CdReadyCallback(s_CdReadAttr.ready_callback);
    if (s_CdReadAttr.read_mode & 1) {
        CdDataCallback(s_CdReadAttr.data_callback);
    }
    CdControlF(CdlPause, NULL);
}

s32 CdRead(s32 sectors, u32* buf, s32 mode) {
    s_CdReadAttr.mode = mode;
    switch (s_CdReadAttr.mode & (CdlModeSize0 | CdlModeSize1)) {
    case 0:
        s_CdReadAttr.size = 0x200;
        break;
    case CdlModeSize1:
        s_CdReadAttr.size = 0x249;
        break;
    default:
        s_CdReadAttr.size = 0x246;
        break;
    }
    s_CdReadAttr.mode |= CdlModeSize1;
    s_CdReadAttr.buf = buf;
    s_CdReadAttr.num_sectors = sectors;
    s_CdReadAttr.sync_callback = CdSyncCallback(NULL);
    s_CdReadAttr.ready_callback = CdReadyCallback(NULL);
    if (s_CdReadAttr.read_mode & 1) {
        s_CdReadAttr.data_callback = CdDataCallback(NULL);
    }
    s_CdReadAttr.start_time = VSync(-1);
    if (CdStatus() & (CdlStatPlay | CdlStatSeek | CdlStatRead)) {
        CdControlB(CdlPause, NULL, NULL);
    }
    return cd_read_retry(0) > 0;
}

//! @bug A read that has ended is started again when this is called more than 60
//! vertical blanks later, and gives -1 after 1200 from its start. cd_read, the
//! only caller, polls without a pause.
s32 CdReadSync(s32 mode, u8* result) {
    s32 n;

    do {
        if (VSync(-1) > s_CdReadAttr.start_time + 1200) {
            n = -1;
        } else if ((s_CdReadAttr.remaining < 0) ||
                   (VSync(-1) > s_CdReadAttr.start_time2 + 60)) {
            cd_read_retry(1);
            n = s_CdReadAttr.num_sectors;
        } else {
            n = s_CdReadAttr.remaining;
        }
    } while (!mode && (n > 0));
    CdReady(1, result);
    return n;
}

CdlCB CdReadCallback(CdlCB func) {
    CdlCB old = s_CdReadCallback;

    s_CdReadCallback = func;
    return old;
}

s32 CdReadMode(s32 mode) {
    s32 prev = s_CdReadAttr.read_mode;

    s_CdReadAttr.read_mode = mode;
    return prev;
}
