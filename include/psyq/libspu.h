// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/include/psyq_private.h (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#ifndef WILD9_PSYQ_LIBSPU_H
#define WILD9_PSYQ_LIBSPU_H

#include "types.h"

#define SPU_OFF 0
#define SPU_ON 1
// Key status, besides SPU_OFF and SPU_ON: keyed off with the envelope still
// sounding, and keyed on with the envelope at 0.
#define SPU_OFF_ENV_ON 2
#define SPU_ON_ENV_OFF 3

#define SPU_TRANSFER_BY_DMA 0
#define SPU_TRANSFER_WAIT 1

// SpuFlush's events.
#define SPU_EVENT_KEY 0x1

// SpuCommonAttr.mask.
#define SPU_COMMON_MVOLL 0x1
#define SPU_COMMON_MVOLR 0x2
#define SPU_COMMON_CDVOLL 0x40
#define SPU_COMMON_CDVOLR 0x80
#define SPU_COMMON_CDMIX 0x200

// SpuVoiceAttr.mask.
#define SPU_VOICE_VOLL 0x1
#define SPU_VOICE_VOLR 0x2
#define SPU_VOICE_PITCH 0x10

// Envelope modes of SpuSetVoiceADSRAttr.
#define SPU_VOICE_LINEARIncN 1
#define SPU_VOICE_LINEARDecN 3
#define SPU_VOICE_EXPIncN 5
#define SPU_VOICE_EXPDec 7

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

// CD and external input attributes of SpuCommonAttr.
typedef struct {
    SpuVolume volume; /* 0x00 */
    s32 reverb;       /* 0x04 */
    s32 mix;          /* 0x08 */
} SpuExtAttr;

// SpuSetCommonAttr's argument; `mask` selects the fields to apply.
typedef struct {
    u32 mask;           /* 0x00 */
    SpuVolume mvol;     /* 0x04 */
    SpuVolume mvolmode; /* 0x08 */
    SpuVolume mvolx;    /* 0x0C */
    SpuExtAttr cd;      /* 0x10 */
    SpuExtAttr ext;     /* 0x1C */
} SpuCommonAttr;

// SpuSetVoiceAttr's argument; `voice` is a voice bit mask and `mask`
// selects the fields to apply.
typedef struct {
    u32 voice;         /* 0x00 */
    u32 mask;          /* 0x04 */
    SpuVolume volume;  /* 0x08 */
    SpuVolume volmode; /* 0x0C */
    SpuVolume volumex; /* 0x10 */
    u16 pitch;         /* 0x14 */
    u16 note;          /* 0x16 */
    u16 sample_note;   /* 0x18 */
    s16 envx;          /* 0x1A */
    u32 addr;          /* 0x1C */
    u32 loop_addr;     /* 0x20 */
    s32 a_mode;        /* 0x24 */
    s32 s_mode;        /* 0x28 */
    s32 r_mode;        /* 0x2C */
    u16 ar;            /* 0x30 */
    u16 dr;            /* 0x32 */
    u16 sr;            /* 0x34 */
    u16 rr;            /* 0x36 */
    u16 sl;            /* 0x38 */
    u16 adsr1;         /* 0x3A */
    u16 adsr2;         /* 0x3C */
} SpuVoiceAttr;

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
