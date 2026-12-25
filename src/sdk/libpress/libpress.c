// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBPRESS LIBPRESS.OBJ. Its string literals replace the labels D_80069D38 to
// D_80069D74 (config/unit_labels.txt).
// Ported from psy-q-decomp src/press/libpress.c and src/press/libpress_regs.h
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries. timeoutMDEC is timeout there.

#include "types.h"
#include "functions.h"

static void MDEC_reset(s32 mode);
static void MDEC_in(u32* block, u32 size);
static void MDEC_out(u32* dst, u32 size);
static s32 MDEC_in_sync(void);
static s32 MDEC_out_sync(void);
static u32 MDEC_status(void);
static s32 timeoutMDEC(const char* name);

// The MDEC command that sets the quantization tables, and the tables.
static u32 s_MdecIq[33] = {
    0x40000001,
    // Luminance.
    0x13101002,
    0x16161310,
    0x16161616,
    0x1B1A181A,
    0x1A1A1B1B,
    0x1B1B1A1A,
    0x1D1D1D1B,
    0x1D222222,
    0x1B1B1D1D,
    0x20201D1D,
    0x26252222,
    0x22232325,
    0x28262623,
    0x30302828,
    0x38382E2E,
    0x5345453A,
    // Chrominance.
    0x13101002,
    0x16161310,
    0x16161616,
    0x1B1A181A,
    0x1A1A1B1B,
    0x1B1B1A1A,
    0x1D1D1D1B,
    0x1D222222,
    0x1B1B1D1D,
    0x20201D1D,
    0x26252222,
    0x22232325,
    0x28262623,
    0x30302828,
    0x38382E2E,
    0x5345453A,
};

// The one that sets the DCT table, and the table.
static u32 s_MdecCoef[33] = {
    0x60000000, 0x5A825A82, 0x5A825A82, 0x5A825A82, 0x5A825A82, 0x6A6D7D8A,
    0x18F8471C, 0xB8E3E707, 0x82759592, 0x30FB7641, 0x89BECF04, 0xCF0489BE,
    0x764130FB, 0xE7076A6D, 0xB8E38275, 0x7D8A471C, 0x959218F8, 0xA57D5A82,
    0x5A82A57D, 0xA57D5A82, 0x5A82A57D, 0x8275471C, 0x6A6D18F8, 0xE7079592,
    0xB8E37D8A, 0x89BE30FB, 0xCF047641, 0x7641CF04, 0x30FB89BE, 0xB8E318F8,
    0x82756A6D, 0x95927D8A, 0xE707471C,
};

// The version record of the library ("Ps", library 0x0E, 4.2), which nothing
// reads: __ps_libinfo__ in psy-q-decomp.
static s32 D_800765DC[2] = {0x210E7350, 0x004246AD};

// DMA channels 0 (MDEC input) and 1 (MDEC output). Nothing reads the pointers
// to channels 2 and 3.
static volatile u32* s_Dma0Madr = (volatile u32*)0x1F801080;
static volatile u32* s_Dma0Bcr = (volatile u32*)0x1F801084;
static volatile u32* s_Dma0Chcr = (volatile u32*)0x1F801088;
static volatile u32* s_Dma1Madr = (volatile u32*)0x1F801090;
static volatile u32* s_Dma1Bcr = (volatile u32*)0x1F801094;
static volatile u32* s_Dma1Chcr = (volatile u32*)0x1F801098;
static volatile u32* s_Dma2Madr = (volatile u32*)0x1F8010A0;
static volatile u32* s_Dma2Bcr = (volatile u32*)0x1F8010A4;
static volatile u32* s_Dma2Chcr = (volatile u32*)0x1F8010A8;
static volatile u32* s_Dma3Madr = (volatile u32*)0x1F8010B0;
static volatile u32* s_Dma3Bcr = (volatile u32*)0x1F8010B4;
static volatile u32* s_Dma3Chcr = (volatile u32*)0x1F8010B8;
static volatile u32* s_Mdec0 = (volatile u32*)0x1F801820;
static volatile u32* s_Mdec1 = (volatile u32*)0x1F801824;
static volatile u32* s_MdecDmaControl = (volatile u32*)0x1F8010F0;

void DecDCTReset(s32 mode) {
    if (mode == 0) {
        ResetCallback();
    }
    MDEC_reset(mode);
}

DECDCTENV* DecDCTGetEnv(DECDCTENV* env) {
    u32* dst = (u32*)env->iq_y;
    u32* src = &s_MdecIq[1];
    s32 i;

    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = (u32*)env->iq_c;
    src = &s_MdecIq[17];
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = (u32*)env->dct;
    src = &s_MdecCoef[1];
    for (i = 31; i != -1; i--) {
        *dst++ = *src++;
    }
    return env;
}

// Takes only the quantization tables of `env`: the DCT table it sends after
// them is the library's own.
DECDCTENV* DecDCTPutEnv(DECDCTENV* env) {
    u32* src = (u32*)env->iq_y;
    u32* dst = &s_MdecIq[1];
    s32 i;

    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = &s_MdecIq[17];
    src = (u32*)env->iq_c;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    MDEC_in(s_MdecIq, 32);
    MDEC_in(s_MdecCoef, 32);
    return env;
}

u16 DecDCTBufSize(u16* bs) { return *bs; }

void DecDCTin(u32* buf, s32 mode) {
    if (mode & 1) {
        *buf &= ~0x08000000;
    } else {
        *buf |= 0x08000000;
    }
    if (mode & 2) {
        *buf |= 0x02000000;
    } else {
        *buf &= ~0x02000000;
    }
    MDEC_in(buf, *(u16*)buf);
}

void DecDCTout(u32* buf, s32 size) { MDEC_out(buf, size); }

s32 DecDCTinSync(s32 mode) {
    s32 result;

    if (mode == 0) {
        result = MDEC_in_sync();
    } else {
        result = (MDEC_status() >> 29) & 1;
    }
    return result;
}

//! @bug With `mode` not 0 this is not the busy bit: bit 24 of the MDEC status
//! says whether the output is signed, and MDEC_out_sync tests that bit of the
//! DMA channel. Nothing calls it.
s32 DecDCToutSync(s32 mode) {
    s32 result;

    if (mode == 0) {
        result = MDEC_out_sync();
    } else {
        result = (MDEC_status() >> 24) & 1;
    }
    return result;
}

void DecDCTinCallback(void* callback) { DMACallback(0, callback); }

void DecDCToutCallback(void* callback) { DMACallback(1, callback); }

static void MDEC_reset(s32 mode) {
    switch (mode) {
    case 0:
        *s_Mdec1 = 0x80000000;
        *s_Dma0Chcr = 0;
        *s_Dma1Chcr = 0;
        *s_Mdec1 = 0x60000000;
        MDEC_in(s_MdecIq, 32);
        MDEC_in(s_MdecCoef, 32);
        return;
    case 1:
        *s_Mdec1 = 0x80000000;
        *s_Dma0Chcr = 0;
        *s_Dma1Chcr = 0;
        *s_Dma1Chcr;
        *s_Mdec1 = 0x60000000;
        return;
    default:
        printf("MDEC_rest:bad option(%d)\n", mode);
        return;
    }
}

// Sends the command word at `block` to the MDEC and the `size` words after it
// by DMA, in blocks of 32.
static void MDEC_in(u32* block, u32 size) {
    MDEC_in_sync();

    *s_MdecDmaControl |= 0x88;
    *s_Dma0Madr = (u32)(block + 1);
    *s_Dma0Bcr = ((size >> 5) << 16) | 0x20;
    *s_Mdec0 = *block;
    *s_Dma0Chcr = 0x01000201;
}

static void MDEC_out(u32* dst, u32 size) {
    MDEC_out_sync();

    *s_MdecDmaControl |= 0x88;
    *s_Dma1Chcr = 0;
    *s_Dma1Madr = (u32)dst;
    *s_Dma1Bcr = ((size >> 5) << 16) | 0x20;
    *s_Dma1Chcr = 0x01000200;
}

static s32 MDEC_in_sync(void) {
    volatile s32 retries = 0x100000;

    while (*s_Mdec1 & 0x20000000) {
        if (--retries == -1) {
            timeoutMDEC("MDEC_in_sync");
            return -1;
        }
    }
    return 0;
}

static s32 MDEC_out_sync(void) {
    volatile s32 retries = 0x100000;

    while (*s_Dma1Chcr & 0x01000000) {
        if (--retries == -1) {
            timeoutMDEC("MDEC_out_sync");
            return -1;
        }
    }
    return 0;
}

static u32 MDEC_status(void) { return *s_Mdec1; }

static s32 timeoutMDEC(const char* name) {
    printf("%s timeout:\n", name);
    *s_Mdec1 = 0x80000000;
    *s_Dma0Chcr = 0;
    *s_Dma1Chcr = 0;
    *s_Dma1Chcr;
    *s_Mdec1 = 0x60000000;
    return 0;
}
