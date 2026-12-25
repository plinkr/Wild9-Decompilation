// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/include/psyq_private.h (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries. DeviceTable, HwCdRom, HwSPU, EvSpCOMP and
// EvSpDR: Ported from psy-q-decomp src/api/gnu/first.c and
// include/psxsdk/kernel.h (MIT, (c) 2024 the psy-q-decomp contributors).

#ifndef WILD9_PSYQ_LIBAPI_H
#define WILD9_PSYQ_LIBAPI_H

#include "types.h"

// Root counter 1, which counts hblanks.
#define RCntCNT1 0xF2000001

#define RCntMdSC 0x0001
#define RCntMdGATE 0x0010
#define RCntMdINTR 0x1000
#define RCntMdNOINTR 0x2000

// Event sources of OpenEvent: the BIOS card file system, the CD-ROM, the SPU
// and the card driver.
#define SwCARD 0xF4000001
#define HwCdRom 0xF0000003
#define HwSPU 0xF0000009
#define HwCARD 0xF0000011

// Event specs: end of I/O, end of a command, data ready, error, timeout, new
// card.
#define EvSpIOE 0x0004
#define EvSpCOMP 0x0020
#define EvSpDR 0x0040
#define EvSpERROR 0x8000
#define EvSpTIMOUT 0x0100
#define EvSpNEW 0x2000

#define EvMdNOINTR 0x2000

// Flags of open. FCREAT takes the file's size in blocks in the high halfword.
#define FREAD 0x0001
#define FWRITE 0x0002
#define FCREAT 0x0200
#define FASYNC 0x8000

#define SEEK_CUR 1

// One root counter's registers at 0x1F801100 + 0x10 * n.
typedef struct {
    u16 rootCounter; /* 0x00 */
    u16 pad_02;      /* 0x02 */
    s16 mode;        /* 0x04 */
    u16 pad_06;      /* 0x06 */
    u16 target;      /* 0x08 */
    u16 pad_0a;      /* 0x0A */
    u32 pad_0c;      /* 0x0C */
} Counter;

// A file found by firstfile and nextfile.
typedef struct DIRENTRY {
    char name[20];         /* 0x00 */
    s32 attr;              /* 0x14 */
    s32 size;              /* 0x18 */
    struct DIRENTRY* next; /* 0x1C */
    s32 head;              /* 0x20 */
    char system[4];        /* 0x24 */
} DIRENTRY;

// `flags` is the first word of the file's I/O block.
typedef s32 (*FirstFileFunc)(s32* flags, s32 arg1, s32 arg2);

// One entry of the BIOS device table, whose address and size in bytes the
// BIOS keeps at 0x150 and 0x154.
typedef struct {
    char* dt_string;            /* 0x00 */
    s32 dt_type;                /* 0x04 */
    s32 dt_bsize;               /* 0x08 */
    char* dt_desc;              /* 0x0C */
    void* dt_init;              /* 0x10 */
    void* dt_open;              /* 0x14 */
    void* dt_strategy;          /* 0x18 */
    void* dt_close;             /* 0x1C */
    void* dt_ioctl;             /* 0x20 */
    void* dt_read;              /* 0x24 */
    void* dt_write;             /* 0x28 */
    void* dt_delete;            /* 0x2C */
    void* dt_undelete;          /* 0x30 */
    FirstFileFunc dt_firstfile; /* 0x34 */
    void* dt_nextfile;          /* 0x38 */
    void* dt_format;            /* 0x3C */
    void* dt_cd;                /* 0x40 */
    void* dt_rename;            /* 0x44 */
    void* dt_remove;            /* 0x48 */
    void* dt_else;              /* 0x4C */
} DeviceTable;

#endif
