// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBCD C_011.OBJ.
// StCdInterrupt and dma_execute: Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_c_011_1.c and libcd_c_011_2.c (MIT, (c) 2026
// Bash Alarmist). mem2mem, the data and the names of the static functions:
// Ported from psy-q-decomp src/cd/c_011.c (MIT, (c) 2024 the psy-q-decomp
// contributors). Both derive from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

// DMA channel control: a transfer is running.
#define DMA_BUSY 0x01000000

static void mem2mem(u32* dst, u32* src, u32 count, s32 unused);
static void dma_execute(
    s32 ch, u32* madr, s32 blocks, s32 size, u32 chcr, u8 mode, s32 unused);

static volatile u8* s_C011Hadr0 = (volatile u8*)0x1F801800;
static volatile u8* s_C011Hadr1 = (volatile u8*)0x1F801801;
static volatile u8* s_C011Hadr2 = (volatile u8*)0x1F801802;
static volatile u8* s_C011Hadr3 = (volatile u8*)0x1F801803;
static volatile u32* s_StDev5Delay = (volatile u32*)0x1F801018;
static volatile u32* s_StComDelay = (volatile u32*)0x1F801020;
static volatile u32* s_StDmaPcr = (volatile u32*)0x1F8010F0;
static volatile DmaIcr* s_StDmaIcr = (volatile DmaIcr*)0x1F8010F4;
static volatile u32* s_StDma1Chcr = (volatile u32*)0x1F801098;
static volatile u32* s_StDma1Madr = (volatile u32*)0x1F801090;
static volatile u32* s_StDma2Chcr = (volatile u32*)0x1F8010A8;
static volatile u32* s_StDma2Madr = (volatile u32*)0x1F8010A0;
static volatile u32* s_StDma3Chcr = (volatile u32*)0x1F8010B8;
static volatile u32* s_StDma3Madr = (volatile u32*)0x1F8010B0;
static volatile u32* s_StDma5Chcr = (volatile u32*)0x1F8010D8;
static volatile u32* s_StDma5Madr = (volatile u32*)0x1F8010D0;
static volatile u32* s_StIntrReg = (volatile u32*)0x1F801070;
static volatile u32* s_StIntrMask = (volatile u32*)0x1F801074;
// The last cause StCdInterrupt noted, 10 for a sector it took; three of its
// returns note none. Not static: PsyQ 4.5 exports it.
s32 debug_cause = 0;

// The header of the current sector: HeaderArea in psy-q-decomp.
static volatile u16* D_8007AAF0;

void StCdInterrupt(void) {
    volatile u16 st[3];
    CdlLOC loc;
    u8 result[8];
    u32 i;
    u32 chcr;
    u32* src;
    u32* dst;

    if (StFinalSector == 1) {
        return;
    }
    if (StRgb24 && (*s_StDma1Chcr & DMA_BUSY)) {
        StCdIntrFlag = 1;
        if (StEmu_Addr) {
            StEmu_Idx++;
        }
        debug_cause = 1;
        return;
    }
    if (CdReady(1, result) == CdlDiskError) {
        return;
    }
    st[1] = result[0];
    st[2] = result[1];
    if (st[1] & CdlStatSeekError) {
        debug_cause = 3;
        return;
    }
    // D_8007AAF0 stays Sony's `volatile u16*` view of the sector header,
    // indexed [0] to [4]: through a StHEADER member the `id` loads are
    // scheduled above the stores to scalar globals and the match is lost.
    D_8007AAF0 = (u16*)(StRingAddr + StRingIdx1);
    if (D_8007AAF0[0] != StFREE) {
        if (StEmu_Addr) {
            StEmu_Idx++;
        }
        debug_cause = 4;
        return;
    }
    *s_C011Hadr0 = 0;
    *s_C011Hadr3 = 0;
    *s_C011Hadr0 = 0;
    *s_C011Hadr3 = 0x80;
    *s_StDev5Delay = 0x20943;
    *s_StComDelay = 0x1323;
    if (!StMode) {
        for (i = 0; i < 4; i++) {
            ((u8*)&loc)[i] = *s_C011Hadr2;
        }
        for (i = 0; i < 8; i++) {
            *s_C011Hadr2;
        }
    }
    chcr = 0x11000000;
    if (StEmu_Addr) {
        mem2mem((u32*)D_8007AAF0, StEmu_Addr + StEmu_Idx * 512, 8, 0);
    } else {
        dma_execute(3, (u32*)D_8007AAF0, 0, 8, chcr, 0, 0);
    }
    while (*s_StDma3Chcr & DMA_BUSY) {
    }
    //! @bug With StMode 1 nothing has set loc. The game's movies use that mode,
    //! and nothing reads it there.
    ((StHEADER*)D_8007AAF0)->loc = loc;
    *s_StDev5Delay = 0x20843;
    *s_StComDelay = 0x1325;
    if ((StSTART_FLAG == 1) && StStartFrame) {
        if (StStartFrame != D_8007AAF0[4]) {
            D_8007AAF0[0] = StFREE;
            if (StEmu_Addr) {
                StEmu_Idx++;
            }
            return;
        }
        StSTART_FLAG = 0;
    }
    if ((D_8007AAF0[0] != 0x160) ||
        (((D_8007AAF0[1] >> 10) & 0x1F) != CChannel)) {
        if (StEmu_Addr) {
            StEmu_Idx = 0;
        } else {
            D_8007AAF0[0];
        }
        debug_cause = 5;
        D_8007AAF0[0] = StFREE;
        return;
    }
    if ((Stsector_offset != D_8007AAF0[2]) ||
        (Stframe_no && (Stframe_no != D_8007AAF0[4]))) {
        Stframe_no = 0;
        Stsector_offset = 0;
        init_ring_status(StRingIdx2, StRingIdx1 - StRingIdx2);
        StRingIdx1 = StRingIdx2;
        D_8007AAF0[0] = StFREE;
        if (StEmu_Addr) {
            StEmu_Idx++;
        }
        debug_cause = 6;
        return;
    }
    if (D_8007AAF0[2] == 0) {
        Stsector_offset = 0;
        Stframe_no = D_8007AAF0[4];
        if (StEndFrame && (Stframe_no >= StEndFrame)) {
            Stframe_no = 0;
            Stsector_offset = 0;
            init_ring_status(StRingIdx2, StRingIdx1 - StRingIdx2);
            StRingIdx1 = StRingIdx2;
            D_8007AAF0[0] = StFREE;
            StSTART_FLAG = 1;
            if (StFunc2) {
                StFunc2();
            }
            if (StEmu_Addr) {
                StEmu_Idx++;
            }
            debug_cause = 7;
            return;
        }
        if ((u32)(StRingSize - StRingIdx1 - 1) < D_8007AAF0[3]) {
            if (!StEndFrame) {
                D_8007AAF0[0] = StREWIND;
                StSTART_FLAG = 1;
                if (StFunc2) {
                    StFunc2();
                }
                if (StEmu_Addr) {
                    StEmu_Idx++;
                }
                debug_cause = 8;
                return;
            }
            // Signed, as the ROM loads it.
            if ((s16)StRingAddr->id != StFREE) {
                D_8007AAF0[0] = StFREE;
                if (StEmu_Addr) {
                    StEmu_Idx++;
                }
                debug_cause = 9;
                return;
            }
            D_8007AAF0[0] = StREWIND;
            dst = (u32*)StRingAddr;
            src = (u32*)D_8007AAF0;
            StRingIdx1 = 0;
            for (i = 0; i < 8; i++) {
                *dst++ = *src++;
            }
            D_8007AAF0 = (u16*)StRingAddr;
        }
        StRingIdx2 = StRingIdx1;
    }
    debug_cause = 10;
    Stsector_offset++;
    StRingBase = (u32*)(StRingAddr + StRingSize) + StRingIdx1 * 504;
    if (StRgb24) {
        chcr = 0x11000000;
        *s_StDev5Delay = 0x20943;
        *s_StComDelay = 0x1323;
    } else {
        *s_StDev5Delay = 0x21020843;
        chcr = 0x11400100;
    }
    if (D_8007AAF0[3] - 1 == D_8007AAF0[2]) {
        StFinalSector = 1;
        if (StEmu_Addr) {
            mem2mem(StRingBase, StEmu_Addr + StEmu_Idx * 512 + 8, 504, 1);
            StEmu_Idx++;
        } else {
            dma_execute(3, StRingBase, 0, 504, chcr, 1, 0);
        }
        Stsector_offset = 0;
        Stframe_no = 0;
        CChannel = StCHANNEL;
    } else {
        if (StEmu_Addr) {
            mem2mem(StRingBase, StEmu_Addr + StEmu_Idx * 512 + 8, 504, 0);
            StEmu_Idx++;
        } else {
            dma_execute(3, StRingBase, 0, 504, chcr, 0, 0);
        }
    }
    *s_StComDelay = 0x1325;
    D_8007AAF0[0] = StBUSY;
    StRingIdx1++;
    if (StEmu_Addr && StFinalSector) {
        data_ready_callback();
    }
}

static void mem2mem(u32* dst, u32* src, u32 count, s32 unused) {
    u32 i;

    for (i = 0; i < count; i++) {
        *dst++ = *src++;
    }
}

static void dma_execute(
    s32 ch, u32* madr, s32 blocks, s32 size, u32 chcr, u8 mode, s32 unused) {
    volatile u32 dummy;
    s32 i;
    volatile u32* p;
    u8 b;
    u32 n;
    u32 m;

    for (i = 0; DMA_CHCR(ch) & DMA_BUSY; i++) {
        if (i == 0x10000) {
            printf("DMA STATUS ERROR %x\n", DMA_CHCR(ch));
            break;
        }
    }
    if (mode == 1) {
        b = s_StDmaIcr->bytes.irqEnable;
        b |= 1 << ch;
        s_StDmaIcr->bytes.irqEnable = b;
        dummy = s_StDmaIcr->word;
    } else {
        b = s_StDmaIcr->bytes.irqEnable;
        b &= ~(1 << ch);
        s_StDmaIcr->bytes.irqEnable = b;
        dummy = s_StDmaIcr->word;
    }
    n = ch << 2;
    n += 3;
    m = 1;
    m <<= n;
    n = *s_StDmaPcr;
    n |= m;
    *s_StDmaPcr = n;
    p = &DMA_CHANNELS[ch].madr;
    *p++ = (u32)madr;
    *p++ = (blocks << 16) | size;
    while (!(*s_C011Hadr0 & CD_DATA_READY)) {
    }
    *p = chcr;
    dummy = *p;
}
