// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBCD SYS.OBJ.
// CdReset, CdComstr, CdIntstr, the CdControl functions with cd_cw, and
// CdIntToPos: Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_sys_2.c, libcd_sys_4.c, libcd_sys_6.c and
// libcd_s_002.c (MIT, (c) 2026 Bash Alarmist). The rest: Ported from
// psy-q-decomp src/cd/sys.c (MIT, (c) 2024 the psy-q-decomp contributors). Both
// derive from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

// BIOS.OBJ defines it as a word; this object reads its low byte.
extern u8 CD_status;

// The commands that take a position, which is sent before them with CdlSetloc.
static s32 s_SetlocCommands[32] = {
    0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0};

s32 CdStatus(void) { return CD_status; }

s32 CdMode(void) { return CD_mode; }

s32 CdLastCom(void) { return CD_com; }

void* CdLastPos(void) { return CD_pos; }

s32 CdReset(s32 mode) {
    if (mode == CdlModeAP) {
        CD_initintr();
        return 1;
    }
    if (CD_init()) {
        return 0;
    }
    if ((mode == CdlModeDA) && CD_initvol()) {
        return 0;
    }
    return 1;
}

void CdFlush(void) { CD_flush(); }

s32 CdSetDebug(s32 level) {
    s32 old = CD_debug;

    CD_debug = level;
    return old;
}

char* CdComstr(u8 com) {
    if (com > 0x1B) {
        return "none";
    }
    return CD_comstr[com];
}

char* CdIntstr(u8 intr) {
    if (intr > 6) {
        return "none";
    }
    return CD_intstr[intr];
}

s32 CdSync(s32 mode, u8* result) { return CD_sync(mode, result); }

s32 CdReady(s32 mode, u8* result) { return CD_ready(mode, result); }

CdlCB CdSyncCallback(CdlCB func) {
    CdlCB old = CD_cbsync;

    CD_cbsync = func;
    return old;
}

CdlCB CdReadyCallback(CdlCB func) {
    CdlCB old = CD_cbready;

    CD_cbready = func;
    return old;
}

// What the three CdControl functions share: up to four tries, each preceded by
// CdlNop when the lid is open and by CdlSetloc for the commands that take a
// position.
static inline s32 cd_cw(u8 com, u8* param, u8* result, s32 noWait) {
    CdlCB old = CD_cbsync;
    s32 count;

    for (count = 3; count != -1; count--) {
        CD_cbsync = NULL;
        if ((com != CdlNop) && (CD_status & CdlStatShellOpen)) {
            CD_cw(CdlNop, NULL, NULL, 0);
        }
        if (param && s_SetlocCommands[com] &&
            CD_cw(CdlSetloc, param, result, 0)) {
            continue;
        }
        CD_cbsync = old;
        if (!CD_cw(com, param, result, noWait)) {
            return 0;
        }
    }
    CD_cbsync = old;
    return -1;
}

s32 CdControl(u8 com, u8* param, u8* result) {
    return cd_cw(com, param, result, 0) == 0;
}

s32 CdControlF(u8 com, u8* param) { return cd_cw(com, param, NULL, 1) == 0; }

s32 CdControlB(u8 com, u8* param, u8* result) {
    if (cd_cw(com, param, result, 0)) {
        return 0;
    }
    return CD_sync(0, result) == CdlComplete;
}

s32 CdMix(CdlATV* vol) {
    CD_vol(vol);
    return 1;
}

s32 CdGetSector(void* madr, s32 size) { return CD_getsector(madr, size) == 0; }

s32 CdGetSector2(void* madr, s32 size) {
    return CD_getsector2(madr, size) == 0;
}

void* CdDataCallback(void* callback) { return DMACallback(3, callback); }

void CdDataSync(s32 mode) { CD_datasync(mode); }

static inline s32 cd_itob(s32 n) { return ((n / 10) << 4) + (n % 10); }

CdlLOC* CdIntToPos(s32 i, CdlLOC* p) {
    i += 150;
    p->sector = cd_itob(i % 75);
    p->second = cd_itob(i / 75 % 60);
    p->minute = cd_itob(i / 75 / 60);
    return p;
}

s32 CdPosToInt(CdlLOC* p) {
    return (btoi(p->minute) * 60 + btoi(p->second)) * 75 + btoi(p->sector) -
           150;
}
