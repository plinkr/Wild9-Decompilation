// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/include/psyq_private.h (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#ifndef WILD9_PSYQ_LIBSPU_H
#define WILD9_PSYQ_LIBSPU_H

#include "types.h"

typedef struct {
    s16 left;
    s16 right;
} SpuVolume;

// One voice's registers, 24 of them from 0x1F801C00.
typedef struct {
    u16 volL;      /* 0x0 */
    u16 volR;      /* 0x2 */
    u16 pitch;     /* 0x4 */
    u16 addr;      /* 0x6 */
    u16 adsr1;     /* 0x8 */
    u16 adsr2;     /* 0xA */
    u16 volumex;   /* 0xC */
    u16 loop_addr; /* 0xE */
} SpuVoiceReg;

// The SPU registers, 0x200 bytes from 0x1F801C00.
typedef struct {
    SpuVoiceReg voice[24]; /* 0x000 */
    SpuVolume main_vol;    /* 0x180 */
    SpuVolume rev_vol;     /* 0x184 */
    u16 key_on[2];         /* 0x188 */
    u16 key_off[2];        /* 0x18C */
    u16 chan_fm[2];        /* 0x190 */
    u16 noise_mode[2];     /* 0x194 */
    u16 rev_mode[2];       /* 0x198 */
    u16 chan_on[2];        /* 0x19C */
    u16 pad_1a0;           /* 0x1A0 */
    u16 rev_work_addr;     /* 0x1A2 */
    u16 irq_addr;          /* 0x1A4 */
    u16 trans_addr;        /* 0x1A6 */
    u16 trans_fifo;        /* 0x1A8 */
    u16 spucnt;            /* 0x1AA */
    u16 data_trans;        /* 0x1AC */
    u16 spustat;           /* 0x1AE */
    SpuVolume cd_vol;      /* 0x1B0 */
    SpuVolume ex_vol;      /* 0x1B4 */
    SpuVolume main_volx;   /* 0x1B8 */
    SpuVolume pad_1bc;     /* 0x1BC */
    u16 rev_reg[32];       /* 0x1C0 */
} SpuRXX;

// The register block by name, or as words indexed by register number.
typedef union {
    volatile SpuRXX rxx;
    volatile u16 raw[0x100];
} SpuUnion;

// One entry of the SpuMalloc table.
typedef struct {
    u32 addr; /* bit 31 free, bit 30 end of table */
    u32 size;
} SPU_MALLOC;

typedef struct {
    u32 mask;        /* 0x00 */
    s32 mode;        /* 0x04 */
    SpuVolume depth; /* 0x08 */
    s32 delay;       /* 0x0C */
    s32 feedback;    /* 0x10 */
} SpuReverbAttr;

// The short register write delay the 4.2 library inlines after a voice
// register store, where psy-q-decomp's version calls _spu_Fw1ts.
static inline void spu_short_delay(void) {
    volatile s32 i;
    volatile s32 t;

    t = 1;
    for (i = 0; i < 2; i++) {
        t *= 13;
    }
}

typedef void (*SpuIRQCallbackProc)(void);
typedef void (*SpuTransferCallbackProc)(void);

#endif
