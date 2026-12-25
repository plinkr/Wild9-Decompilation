// SPDX-License-Identifier: AGPL-3.0-or-later
// CdReadAttr, CdIntr, CdInitTab and the CdlMAX constants ported from
// psy-q-decomp src/cd/cdread.c, src/cd/bios.c and src/cd/libcd.h (MIT, (c) 2024
// the psy-q-decomp contributors); the names of the ring states from
// eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libcd_c_011_1.c, and
// CdAlarm, CdlDIR and CdlLBA from its include/psyq_private.h (MIT, (c) 2026
// Bash Alarmist); the public types follow sotn-decomp include/psxsdk/libcd.h
// (AGPL-3.0). All derive from Sony's PsyQ libraries.

#ifndef WILD9_PSYQ_LIBCD_H
#define WILD9_PSYQ_LIBCD_H

#include "types.h"

#define CdlNop 0x01
#define CdlSetloc 0x02
#define CdlPlay 0x03
#define CdlReadN 0x06
#define CdlPause 0x09
#define CdlReset 0x0A
#define CdlMute 0x0B
#define CdlDemute 0x0C
#define CdlSetmode 0x0E
#define CdlGetTN 0x13
#define CdlGetTD 0x14
#define CdlReadS 0x1B

#define CdlNoIntr 0x00
#define CdlDataReady 0x01
#define CdlComplete 0x02
#define CdlAcknowledge 0x03
#define CdlDataEnd 0x04
#define CdlDiskError 0x05

#define CdlModeDA 0x01
#define CdlModeAP 0x02
#define CdlModeRept 0x04
#define CdlModeSize0 0x10
#define CdlModeSize1 0x20
#define CdlModeRT 0x40
#define CdlModeSpeed 0x80
// For CdRead2: hands the sectors to the streaming library.
#define CdlModeStream 0x100

#define CdlStatError 0x01
#define CdlStatSeekError 0x04
#define CdlStatIdError 0x08
#define CdlStatShellOpen 0x10
#define CdlStatRead 0x20
#define CdlStatSeek 0x40
#define CdlStatPlay 0x80

// The limits of CdSearchFile: files in a directory, directories, and levels.
#define CdlMAXFILE 64
#define CdlMAXDIR 128
#define CdlMAXLEVEL 8

// The state of a slot of the stream ring (StHEADER.id): free, the ring goes
// back to its start here, the first slot of a complete frame, and written by
// StCdInterrupt. 4 is a frame StGetNext gave out, until StFreeRing.
#define StFREE 0
#define StREWIND 1
#define StCOMPLETE 2
#define StBUSY 3

// A BCD byte to an integer.
#define btoi(b) ((b) / 16 * 10 + (b) % 16)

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

// A little endian word of an ISO9660 record, byte aligned on the disc:
// copying it reproduces the inlined memcpy of ISO9660.OBJ.
typedef struct {
    u8 b0, b1, b2, b3;
} IsoLE32;

// A sector number, as a word or as the bytes it was copied from.
typedef union {
    s32 addr;
    IsoLE32 i;
} CdlLBA;

// A directory of the ISO9660 path table cache (ISO9660.OBJ).
typedef struct {
    s32 number;      /* 0x00 */
    s32 parent;      /* 0x04 */
    CdlLBA lba;      /* 0x08 */
    char name[0x20]; /* 0x0C */
} CdlDIR;

// The primary volume descriptor (sector 16), as ISO9660.OBJ checks it.
typedef struct {
    u8 type;           /* 0x00 */
    char id[5];        /* 0x01 "CD001" */
    u8 pad06[0x86];    /* 0x06 */
    IsoLE32 pathTable; /* 0x8C sector of the little endian path table */
    u8 pad90[0x770];   /* 0x90 */
} IsoPVD;

// One path table record; the next one starts at the even size after name.
typedef struct {
    u8 nameLen;    /* 0x00 */
    u8 extAttrLen; /* 0x01 */
    IsoLE32 lba;   /* 0x02 */
    u8 parent;     /* 0x06 low byte of the parent directory number */
    u8 unk7;       /* 0x07 */
    char name[1];  /* 0x08 nameLen bytes */
} IsoPathRecord;

// One directory record, `len` bytes long.
typedef struct {
    u8 len;         /* 0x00 */
    u8 extAttrLen;  /* 0x01 */
    IsoLE32 lba;    /* 0x02 */
    u8 pad06[4];    /* 0x06 */
    IsoLE32 size;   /* 0x0A */
    u8 pad0E[0x12]; /* 0x0E */
    u8 nameLen;     /* 0x20 */
    char name[1];   /* 0x21 nameLen bytes */
} IsoDirRecord;

// ISO9660.OBJ's sector buffer: the volume descriptor, then the path table,
// then a directory.
typedef union {
    u8 data[0x800];
    IsoPVD pvd;
} IsoSector;

// One DMA channel's registers at 0x1F801080 + 0x10 * n (C_011.OBJ starts a
// transfer by writing them in this order).
typedef struct {
    u32 madr; /* 0x00 memory address */
    u32 bcr;  /* 0x04 block count << 16 | block size */
    u32 chcr; /* 0x08 control; bit 24 busy */
    u32 unkC; /* 0x0C */
} DmaChannel;

#define DMA_CHANNELS ((volatile DmaChannel*)0x1F801080)

// Channel n's CHCR as one address: C_011.OBJ polls it as `0x1F801088 + n * 16`
// (one lw with the folded constant), which DMA_CHANNELS[n].chcr does not give.
#define DMA_CHCR(n) (*(volatile u32*)(0x1F801088 + ((n) << 4)))

// The DMA interrupt register (DICR, 0x1F8010F4): C_011.OBJ sets or clears a
// channel's bit (`1 << n`) in its third byte, then reads the word back.
typedef union {
    u32 word;
    struct {
        u8 unk0;      /* 0x00 */
        u8 unk1;      /* 0x01 */
        u8 irqEnable; /* 0x02 one bit per channel */
        u8 unk3;      /* 0x03 */
    } bytes;
} DmaIcr;

// The status register of the CD-ROM (0x1F801800): there are bytes of the
// sector.
#define CD_DATA_READY 0x40

// The states of BIOS.OBJ: the last interrupt (Cdl*) for the command, for a
// sector and for the end of the data. `sync` is 0 while a command runs and
// CdlComplete once taken; the other two are 0 once taken.
typedef struct {
    u8 sync;  /* 0x0 */
    u8 ready; /* 0x1 */
    u8 end;   /* 0x2 */
} CdIntr;

// What CD_init prints the address of.
typedef struct {
    volatile CdIntr* intr; /* 0x00 */
    u8 (*result)[8];       /* 0x04 */
    u8* com;               /* 0x08 */
    s32* status;           /* 0x0C */
    u8* pos;               /* 0x10 */
    char* rcsid;           /* 0x14 */
} CdInitTab;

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
