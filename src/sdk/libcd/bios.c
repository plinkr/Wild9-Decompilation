// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBCD BIOS.OBJ.
// The functions but getintr, CD_vol and CD_set_test_parmnum: Ported from
// eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libcd_bios_1.c to
// libcd_bios_3.c (MIT, (c) 2026 Bash Alarmist). Those three, the data and the
// names of the static functions: Ported from psy-q-decomp src/cd/bios.c (MIT,
// (c) 2024 the psy-q-decomp contributors). Both derive from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"

// DMA channel control: a transfer is running.
#define DMA_BUSY 0x01000000

// The status register of the CD-ROM: there are bytes of the result.
#define CD_RESULT_READY 0x20

// The version record of the library ("Ps", library 0x04, 4.2), which nothing
// reads: __ps_libinfo__ in psy-q-decomp.
static s32 D_80075FE4[2] = {0x21047350, 0x004237AD};

CdlCB CD_cbsync = NULL;
CdlCB CD_cbready = NULL;
// Nothing uses it: CDREAD.OBJ keeps the callback of CdReadCallback.
CdlCB CD_cbread = NULL;
s32 CD_debug = 0;
// The first two bytes of the last result that carries the status: the drive
// status and, after an error, its code.
s32 CD_status = 0;
s32 CD_status1 = 0;
// How many times the lid was opened.
s32 CD_nopen = 0;
u8 CD_pos[4] = {2, 0, 0, 0};
u8 CD_mode = 0;
u8 CD_com = 0;
// 1 while LIBDS drives the CD-ROM; nothing in the game sets it.
s32 DS_active = 0;
// Not static: the PsyQ signatures list it as an external symbol.
s32 StMode;
char* CD_comstr[32] = {
    "CdlSync",    "CdlNop",
    "CdlSetloc",  "CdlPlay",
    "CdlForward", "CdlBackward",
    "CdlReadN",   "CdlStandby",
    "CdlStop",    "CdlPause",
    "CdlReset",   "CdlMute",
    "CdlDemute",  "CdlSetfilter",
    "CdlSetmode", "?",
    "CdlGetlocL", "CdlGetlocP",
    "?",          "CdlGetTN",
    "CdlGetTD",   "CdlSeekL",
    "CdlSeekP",   "?",
    "?",          "?",
    "?",          "CdlReadS",
    "?",          "?",
    "?",          "?"};
char* CD_intstr[8] = {"NoIntr",  "DataReady", "Complete", "Acknowledge",
                      "DataEnd", "DiskError", "?",        "?"};
// By command: whether a complete follows its acknowledge, whether issuing it
// clears the ready state, whether its acknowledge carries the drive status, and
// how many parameters it takes.
static s32 s_CdComAttr[4][32] = {
    {0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0,
     0, 0, 1, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0},
    {0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0,
     0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
     0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 1, 0,
     0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};
static volatile u8* s_CdReg0 = (volatile u8*)0x1F801800;
static volatile u8* s_CdReg1 = (volatile u8*)0x1F801801;
static volatile u8* s_CdReg2 = (volatile u8*)0x1F801802;
static volatile u8* s_CdReg3 = (volatile u8*)0x1F801803;
static volatile u32* s_CdComDelay = (volatile u32*)0x1F801020;
static volatile SpuRXX* s_CdSpu = (volatile SpuRXX*)0x1F801C00;
static volatile CdIntr s_CdIntr = {0, 0, 0};

// The results behind the sync, ready and end states.
static u8 s_CdResult[3][8];
static CdAlarm s_CdAlarm;

static inline void cd_memcpy(void* dst, volatile void* src, u32 n) {
    u8* d = (u8*)dst;
    u8* s = (u8*)src;

    if (d == NULL) {
        return;
    }
    while (n--) {
        *d++ = *s++;
    }
}

// Arms the timeout: 960 vertical blanks (16 s at 60 Hz) from now.
//! @bug The alarm is shared: a CD_sync or CD_ready from an interrupt arms it
//! again for the wait it interrupted. While music plays, CdMusicVsyncTick does
//! so every vertical blank, and a command the drive never answers never times
//! out.
static inline void cd_set_alarm(char* name) {
    s_CdAlarm.time = VSync(-1) + 960;
    s_CdAlarm.count = 0;
    s_CdAlarm.name = name;
}

// -1 once the timeout expired or after 0x3C0000 polls, after reporting it
// and flushing the controller.
static inline s32 cd_get_alarm(void) {
    if ((s_CdAlarm.time < VSync(-1)) || (s_CdAlarm.count++ > 0x3C0000)) {
        puts("CD timeout: ");
        printf("%s:(%s) Sync=%s, Ready=%s\n", s_CdAlarm.name, CD_comstr[CD_com],
               CD_intstr[s_CdIntr.sync], CD_intstr[s_CdIntr.ready]);
        CD_flush();
        return -1;
    }
    return 0;
}

static s32 getintr(void) {
    volatile u8 intr;
    volatile u8 buf[8];
    s32 i;
    s32 j;
    s32 error;

    *s_CdReg0 = 1;

    intr = *s_CdReg3 & 7;

    if (intr == 0) {
        return 0;
    }

    error = 0;

    while (intr != (*s_CdReg3 & 7)) {
        intr = *s_CdReg3 & 7;
    }

    for (i = 0; i < 8; i++) {
        if (!(*s_CdReg0 & CD_RESULT_READY)) {
            break;
        }
        buf[i] = *s_CdReg1;
    }
    for (j = i; j < 8; j++) {
        buf[j] = 0;
    }

    *s_CdReg0 = 1;
    *s_CdReg3 = 7;
    *s_CdReg2 = 7;
    if ((intr != CdlAcknowledge) || s_CdComAttr[2][CD_com]) {
        if (!(CD_status & CdlStatShellOpen) && (buf[0] & CdlStatShellOpen)) {
            CD_nopen++;
        }
        CD_status = buf[0];
        CD_status1 = buf[1];
        error = CD_status & (CdlStatError | CdlStatSeekError | CdlStatIdError |
                             CdlStatShellOpen);
    }
    if (intr == CdlDiskError) {
        if (CD_debug > 0) {
            printf("DiskError: ");
        }
        if (CD_debug > 0) {
            printf("com=%s,code=(%02x:%02x)\n", CD_comstr[CD_com], CD_status,
                   CD_status1);
        }
    }
    switch (intr) {
    case CdlAcknowledge:
        if (error) {
            s_CdIntr.sync = CdlDiskError;
            cd_memcpy(s_CdResult[0], buf, sizeof(buf));
            return 2;
        }
        if (s_CdComAttr[0][CD_com]) {
            s_CdIntr.sync = CdlAcknowledge;
            cd_memcpy(s_CdResult[0], buf, sizeof(buf));
            return 1;
        }
        s_CdIntr.sync = CdlComplete;
        cd_memcpy(s_CdResult[0], buf, sizeof(buf));
        return 2;
    case CdlComplete:
        s_CdIntr.sync = error ? CdlDiskError : CdlComplete;
        cd_memcpy(s_CdResult[0], buf, sizeof(buf));
        return 2;
    case CdlDataReady:
        if (error && (i == 1)) {
            error = 0;
        }
        s_CdIntr.ready = error ? CdlDiskError : CdlDataReady;
        cd_memcpy(s_CdResult[1], buf, sizeof(buf));
        *s_CdReg0 = 0;
        *s_CdReg3 = 0;
        return 4;
    case CdlDataEnd:
        s_CdIntr.ready = s_CdIntr.end = CdlDataEnd;
        cd_memcpy(s_CdResult[2], buf, sizeof(buf));
        cd_memcpy(s_CdResult[1], buf, sizeof(buf));
        return 4;
    case CdlDiskError:
        s_CdIntr.sync = s_CdIntr.ready = CdlDiskError;
        cd_memcpy(s_CdResult[0], buf, sizeof(buf));
        cd_memcpy(s_CdResult[1], buf, sizeof(buf));
        return 6;
    default:
        puts("CDROM: unknown intr");
        printf("(%d)\n", intr);
        return 0;
    }
}

// The interrupt handler. CD_sync, CD_ready and CD_cw also run it by hand when
// the caller is itself inside a callback and interrupts cannot arrive.
static inline void cd_callback(void) {
    s32 intr;
    u8 reg;

    reg = *s_CdReg0 & 3;
    while ((intr = getintr()) != 0) {
        if ((intr & 4) && CD_cbready) {
            CD_cbready(s_CdIntr.ready, s_CdResult[1]);
        }
        if ((intr & 2) && CD_cbsync) {
            CD_cbsync(s_CdIntr.sync, s_CdResult[0]);
        }
    }
    *s_CdReg0 = reg;
}

s32 CD_sync(s32 mode, u8* result) {
    s32 sync;

    cd_set_alarm("CD_sync");
    while (1) {
        if (cd_get_alarm()) {
            return -1;
        }
        if (CheckCallback()) {
            cd_callback();
        }
        sync = s_CdIntr.sync;
        if ((sync == CdlComplete) || (sync == CdlDiskError)) {
            s_CdIntr.sync = CdlComplete;
            cd_memcpy(result, s_CdResult[0], 8);
            return sync;
        }
        if (mode) {
            return 0;
        }
    }
}

s32 CD_ready(s32 mode, u8* result) {
    s32 c;
    s32 ready;

    cd_set_alarm("CD_ready");
    while (1) {
        if (cd_get_alarm()) {
            return -1;
        }
        if (CheckCallback()) {
            cd_callback();
        }
        c = s_CdIntr.end;
        if (c != 0) {
            s_CdIntr.end = CdlNoIntr;
            cd_memcpy(result, s_CdResult[2], 8);
            return c;
        }
        ready = s_CdIntr.ready;
        if (ready != 0) {
            s_CdIntr.ready = CdlNoIntr;
            cd_memcpy(result, s_CdResult[1], 8);
            return ready;
        }
        if (mode) {
            return 0;
        }
    }
}

s32 CD_cw(u8 com, u8* param, u8* result, s32 noWait) {
    s32 i;

    if (CD_debug > 1) {
        printf("%s...\n", CD_comstr[com]);
    }
    if (s_CdComAttr[3][com] && (param == NULL)) {
        if (CD_debug > 0) {
            printf("%s: no param\n", CD_comstr[com]);
        }
        return -2;
    }
    CD_sync(0, NULL);
    if (com == CdlSetloc) {
        for (i = 0; i < 4; i++) {
            CD_pos[i] = param[i];
        }
    }
    if (com == CdlSetmode) {
        CD_mode = param[0];
    }
    s_CdIntr.sync = CdlNoIntr;
    if (s_CdComAttr[1][com]) {
        s_CdIntr.ready = CdlNoIntr;
    }
    *s_CdReg0 = 0;
    for (i = 0; i < s_CdComAttr[3][com]; i++) {
        *s_CdReg2 = param[i];
    }
    CD_com = com;
    *s_CdReg1 = com;
    if (noWait) {
        return 0;
    }
    cd_set_alarm("CD_cw");
    while (s_CdIntr.sync == CdlNoIntr) {
        if (cd_get_alarm()) {
            return -1;
        }
        if (CheckCallback()) {
            cd_callback();
        }
    }
    cd_memcpy(result, s_CdResult[0], 8);
    return -(s_CdIntr.sync == CdlDiskError);
}

// CD_vol, CD_flush and CD_initintr are inline: CD_initvol and CD_init hold
// copies of them.
inline s32 CD_vol(CdlATV* vol) {
    *s_CdReg0 = 2;
    *s_CdReg2 = vol->val0;
    *s_CdReg3 = vol->val1;
    *s_CdReg0 = 3;
    *s_CdReg1 = vol->val2;
    *s_CdReg2 = vol->val3;
    *s_CdReg3 = 0x20;
    return 0;
}

inline void CD_flush(void) {
    *s_CdReg0 = 1;
    while (*s_CdReg3 & 7) {
        *s_CdReg0 = 1;
        *s_CdReg3 = 7;
        *s_CdReg2 = 7;
    }
    s_CdIntr.ready = s_CdIntr.end = CdlNoIntr;
    s_CdIntr.sync = CdlComplete;
    *s_CdReg0 = 0;
    *s_CdReg3 = 0;
    *s_CdComDelay = 0x1325;
}

s32 CD_initvol(void) {
    CdlATV vol;

    if ((s_CdSpu->main_volx.left == 0) && (s_CdSpu->main_volx.right == 0)) {
        s_CdSpu->main_vol.left = 0x3FFF;
        s_CdSpu->main_vol.right = 0x3FFF;
    }
    s_CdSpu->cd_vol.left = 0x3FFF;
    s_CdSpu->cd_vol.right = 0x3FFF;
    s_CdSpu->spucnt = 0xC001;
    vol.val0 = vol.val2 = 0x80;
    vol.val1 = vol.val3 = 0;
    CD_vol(&vol);
    return 0;
}

inline void CD_initintr(void) {
    CD_cbready = NULL;
    CD_cbsync = NULL;
    CD_status1 = 0;
    CD_status = 0;
    ResetCallback();
    InterruptCallback(2, cd_callback);
}

// The version string of bios.c is only reached from here.
static CdInitTab s_CdInitTab = {
    &s_CdIntr, s_CdResult,
    &CD_com,   &CD_status,
    CD_pos,    "$Id: bios.c,v 1.86 1997/03/28 07:42:42 makoto Exp $",
};

s32 CD_init(void) {
    puts("CD_init:");
    printf("addr=%08x\n", &s_CdInitTab);
    CD_com = 0;
    CD_mode = 0;
    CD_initintr();
    CD_flush();
    CD_cw(CdlNop, NULL, NULL, 0);
    if (CD_status & CdlStatShellOpen) {
        CD_cw(CdlNop, NULL, NULL, 0);
    }
    if (CD_cw(CdlReset, NULL, NULL, 0)) {
        return -1;
    }
    if (CD_cw(CdlDemute, NULL, NULL, 0)) {
        return -1;
    }
    if (CD_sync(0, NULL) != CdlComplete) {
        return -1;
    }
    return 0;
}

// The CD-ROM bus delay, and DMA channel 3 (CD-ROM).
static volatile u32* s_CdDev5Delay = (volatile u32*)0x1F801018;
static volatile u32* s_CdDmaControl = (volatile u32*)0x1F8010F0;
static volatile u32* s_CdDmaMadr = (volatile u32*)0x1F8010B0;
static volatile u32* s_CdDmaBcr = (volatile u32*)0x1F8010B4;
static volatile u32* s_CdDmaChcr = (volatile u32*)0x1F8010B8;

s32 CD_datasync(s32 mode) {
    s32 ret;

    cd_set_alarm("CD_datasync");
    while (1) {
        if (cd_get_alarm()) {
            ret = -1;
            break;
        }
        if (!(*s_CdDmaChcr & DMA_BUSY)) {
            ret = 0;
            break;
        }
        if (mode) {
            ret = 1;
            break;
        }
    }
    return ret;
}

s32 CD_getsector(void* madr, s32 size) {
    *s_CdReg0 = 0;
    *s_CdReg3 = 0x80;
    *s_CdDev5Delay = 0x20943;
    *s_CdComDelay = 0x1323;
    *s_CdDmaControl |= 0x8000;
    *s_CdDmaMadr = (u32)madr;
    *s_CdDmaBcr = size | 0x10000;

    while (!(*s_CdReg0 & CD_DATA_READY)) {
    }

    *s_CdDmaChcr = 0x11000000;
    while (*s_CdDmaChcr & DMA_BUSY) {
    }

    *s_CdComDelay = 0x1325;
    return 0;
}

s32 CD_getsector2(void* madr, s32 size) {
    volatile s32 chcr;

    *s_CdReg0 = 0;
    *s_CdReg3 = 0x80;
    *s_CdDev5Delay = 0x21020843;
    *s_CdComDelay = 0x1325;
    *s_CdDmaControl |= 0x8000;
    *s_CdDmaMadr = (u32)madr;
    *s_CdDmaBcr = size | 0x10000;

    while (!(*s_CdReg0 & CD_DATA_READY)) {
    }

    *s_CdDmaChcr = 0x11400100;
    chcr = *s_CdDmaChcr;
    return 0;
}

void CD_set_test_parmnum(s32 num) { s_CdComAttr[3][25] = num; }
