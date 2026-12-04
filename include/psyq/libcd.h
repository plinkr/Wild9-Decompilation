// SPDX-License-Identifier: AGPL-3.0-or-later
// CdReadAttr ported from psy-q-decomp src/cd/cdread.c (MIT, (c) 2024 the
// psy-q-decomp contributors); the public types follow sotn-decomp
// include/psxsdk/libcd.h (AGPL-3.0). Both derive from Sony's PsyQ libraries.

#ifndef WILD9_PSYQ_LIBCD_H
#define WILD9_PSYQ_LIBCD_H

#include "types.h"

#define CdlNop 0x01
#define CdlSetloc 0x02
#define CdlReadN 0x06
#define CdlPause 0x09
#define CdlSetmode 0x0E

#define CdlDataReady 0x01
#define CdlComplete 0x02
#define CdlAcknowledge 0x03
#define CdlDataEnd 0x04
#define CdlDiskError 0x05

#define CdlModeSize0 0x10
#define CdlModeSize1 0x20

#define CdlStatError 0x01
#define CdlStatSeekError 0x04
#define CdlStatIdError 0x08
#define CdlStatShellOpen 0x10
#define CdlStatRead 0x20
#define CdlStatSeek 0x40
#define CdlStatPlay 0x80

typedef void (*CdlCB)(u8, u8*);

typedef struct {
    u8 minute;
    u8 second;
    u8 sector;
    u8 track;
} CdlLOC;

// CD audio to SPU attenuation.
typedef struct {
    u8 val0; /* CD left to SPU left */
    u8 val1; /* CD left to SPU right */
    u8 val2; /* CD right to SPU right */
    u8 val3; /* CD right to SPU left */
} CdlATV;

typedef struct {
    CdlLOC pos;    /* 0x00 */
    u32 size;      /* 0x04 */
    char name[16]; /* 0x08 */
} CdlFILE;

// A directory of the ISO9660 path table cache (ISO9660.OBJ).
typedef struct {
    s32 number;      /* 0x00 */
    s32 parent;      /* 0x04 */
    s32 lba;         /* 0x08 */
    char name[0x20]; /* 0x0C */
} CdlDIR;

// A little endian sector number read from an unaligned field: copying the
// byte struct reproduces the inlined memcpy of ISO9660.OBJ.
typedef union {
    s32 addr;
    struct {
        u8 b0, b1, b2, b3;
    } i;
} CdlLBA;

// The command timeout of BIOS.OBJ.
typedef struct {
    s32 time;   /* 0x0 VSync count it expires at */
    s32 count;  /* 0x4 polls so far */
    char* name; /* 0x8 the waiting function, for the message */
} CdAlarm;

// Header of a streamed sector, as the ring buffer stores it.
typedef struct {
    u16 id;         /* 0x00 */
    u16 type;       /* 0x02 */
    u16 secCount;   /* 0x04 */
    u16 nSectors;   /* 0x06 */
    u32 frameCount; /* 0x08 */
    u32 frameSize;  /* 0x0C */
    u16 width;      /* 0x10 */
    u16 height;     /* 0x12 */
    u32 dummy1;     /* 0x14 */
    u32 dummy2;     /* 0x18 */
    CdlLOC loc;     /* 0x1C */
} StHEADER;

// State of the CdRead transfer in progress (CDREAD.OBJ).
typedef struct {
    s32 num_sectors;         /* 0x00 */
    u32* buf;                /* 0x04 */
    u32* cur_buf;            /* 0x08 */
    s32 mode;                /* 0x0C */
    s32 size;                /* 0x10 */
    s32 remaining;           /* 0x14 */
    s32 start_time2;         /* 0x18 */
    s32 start_time;          /* 0x1C */
    s32 pos;                 /* 0x20 */
    CdlCB sync_callback;     /* 0x24 */
    CdlCB ready_callback;    /* 0x28 */
    void (*data_callback)(); /* 0x2C */
    s32 read_mode;           /* 0x30 */
    u8* result;              /* 0x34 */
} CdReadAttr;

#endif
